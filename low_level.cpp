#include <chrono>
#include <iomanip>
#include <iostream>
#include <omp.h>
#include <string>
#include <vector>

#include <Eigen/Dense>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class Task {
public:
  int identifier;
  int size;
  Eigen::MatrixXd a;
  Eigen::VectorXd b;
  Eigen::VectorXd x;
  double time;

  // Constructeur via size
  explicit Task(int size)
      : identifier(0),
        size(size),
        a(Eigen::MatrixXd::Random(size, size)),
        b(Eigen::VectorXd::Random(size)),
        x(Eigen::VectorXd::Zero(size)),
        time(0.0) {}

  // Constructeur depuis un objet JSON
  explicit Task(const json &j)
      : identifier(j.at("identifier").get<int>()),
        size(j.at("size").get<int>()),
        a(size, size),
        b(size),
        x(size),
        time(j.at("time").get<double>()) {
    const auto &ja = j.at("a");
    const auto &jb = j.at("b");
    const auto &jx = j.at("x");

    for (int i = 0; i < size; ++i) {
      b(i) = jb[i].get<double>();
      x(i) = jx[i].get<double>();
      const auto &row = ja[i];
      for (int k = 0; k < size; ++k) {
        a(i, k) = row[k].get<double>();
      }
    }
  }

  // Resolution de a * x = b avec mesure du temps
  void work() {
    auto start = std::chrono::high_resolution_clock::now();
    x = a.partialPivLu().solve(b);
    auto end = std::chrono::high_resolution_clock::now();
    time = std::chrono::duration<double>(end - start).count();
  }

  // Serialisation vers JSON (string)
  std::string to_json() const {
    std::vector<std::vector<double>> a_vec(size, std::vector<double>(size));
    std::vector<double> b_vec(size);
    std::vector<double> x_vec(size);

    for (int i = 0; i < size; ++i) {
      b_vec[i] = b(i);
      x_vec[i] = x(i);
      for (int k = 0; k < size; ++k) {
        a_vec[i][k] = a(i, k);
      }
    }

    json j = {
        {"identifier", identifier},
        {"size", size},
        {"a", a_vec},
        {"b", b_vec},
        {"x", x_vec},
        {"time", time},
    };
    return j.dump();
  }
};

template <typename SolverFunc>
void bench_solver(const std::string &name, const Eigen::MatrixXd &a,
                  const Eigen::VectorXd &b, SolverFunc solver) {
  auto start = std::chrono::high_resolution_clock::now();
  Eigen::VectorXd x = solver(a, b);
  auto end = std::chrono::high_resolution_clock::now();
  double elapsed = std::chrono::duration<double>(end - start).count();
  double rel_err = (a * x - b).norm() / b.norm();

  std::cout << "| " << std::left << std::setw(22) << name << " | "
            << std::fixed << std::setprecision(4) << std::setw(10) << elapsed
            << " | " << std::scientific << std::setprecision(2) << rel_err
            << " |\n";
}

void run_benchmark() {
  int max_threads = omp_get_max_threads();
  Eigen::setNbThreads(max_threads);

  // 1. Comparaison des solveurs lineaires (taille 1000)
  const int n_solver = 1000;
  Task t_solver(n_solver);
  std::cout << "\n=== 1. Comparaison des solveurs Eigen (size = " << n_solver
            << ", threads = " << Eigen::nbThreads() << ") ===\n";
  std::cout << "| Solveur                | Temps (s)  | Erreur rel. |\n";
  std::cout << "|------------------------|------------|-------------|\n"
            << std::flush;

  bench_solver("partialPivLu", t_solver.a, t_solver.b,
               [](const auto &a, const auto &b) -> Eigen::VectorXd {
                 return a.partialPivLu().solve(b);
               });
  bench_solver("fullPivLu", t_solver.a, t_solver.b,
               [](const auto &a, const auto &b) -> Eigen::VectorXd {
                 return a.fullPivLu().solve(b);
               });
  bench_solver("householderQr", t_solver.a, t_solver.b,
               [](const auto &a, const auto &b) -> Eigen::VectorXd {
                 return a.householderQr().solve(b);
               });
  bench_solver("colPivHouseholderQr", t_solver.a, t_solver.b,
               [](const auto &a, const auto &b) -> Eigen::VectorXd {
                 return a.colPivHouseholderQr().solve(b);
               });

  // 2. Impact du multithreading OpenMP (taille 2500, partialPivLu)
  const int n_omp = 2500;
  Task t_omp(n_omp);
  std::cout << "\n=== 2. Scaling OpenMP avec partialPivLu (size = " << n_omp
            << ", max threads = " << max_threads << ") ===\n";
  std::cout << "| Threads | Temps (s)  | Speedup |\n";
  std::cout << "|---------|------------|---------|\n" << std::flush;

  std::vector<int> candidates = {1, 2, 4, 8, 12, 16, max_threads};
  double base_time = 0.0;
  int last_tested = 0;

  for (int threads : candidates) {
    if (threads > max_threads || threads <= last_tested)
      continue;
    last_tested = threads;

    Eigen::setNbThreads(threads);
    auto start = std::chrono::high_resolution_clock::now();
    Eigen::VectorXd x = t_omp.a.partialPivLu().solve(t_omp.b);
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double>(end - start).count();

    if (threads == 1)
      base_time = elapsed;
    double speedup = base_time / elapsed;

    std::cout << "| " << std::setw(7) << threads << " | " << std::fixed
              << std::setprecision(4) << std::setw(10) << elapsed << " | "
              << std::setprecision(2) << speedup << "x |\n" << std::flush;
  }
}

int main(int argc, char *argv[]) {
  if (argc > 1 && std::string(argv[1]) == "--bench") {
    run_benchmark();
    return 0;
  }

  const std::string url = "http://127.0.0.1:8000";
  std::cout << "Minion C++ pret (threads Eigen : " << Eigen::nbThreads()
            << "), en attente de taches sur " << url << "..." << std::endl;

  while (true) {
    cpr::Response get_res = cpr::Get(cpr::Url{url});
    if (get_res.status_code != 200) {
      std::cerr << "Erreur GET (" << get_res.status_code
                << ") : " << get_res.error.message << std::endl;
      break;
    }

    json data = json::parse(get_res.text);
    Task task(data);

    std::cout << "[Minion C++] Calcul de la tache " << task.identifier
              << " (taille " << task.size << ")..." << std::endl;
    task.work();
    std::cout << "[Minion C++] Tache " << task.identifier << " terminee en "
              << task.time << " s." << std::endl;

    cpr::Response post_res = cpr::Post(
        cpr::Url{url}, cpr::Body{task.to_json()},
        cpr::Header{{"Content-Type", "application/json"}});

    if (post_res.status_code != 200) {
      std::cerr << "Erreur POST (" << post_res.status_code
                << ") : " << post_res.error.message << std::endl;
      break;
    }
  }

  return 0;
}