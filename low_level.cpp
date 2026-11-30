#include <chrono>
#include <iostream>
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

  // Résolution de a * x = b avec mesure du temps
  void work() {
    auto start = std::chrono::high_resolution_clock::now();
    x = a.partialPivLu().solve(b);
    auto end = std::chrono::high_resolution_clock::now();
    time = std::chrono::duration<double>(end - start).count();
  }

  // Sérialisation vers JSON (string)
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

int main() {
  const std::string url = "http://127.0.0.1:8000";
  std::cout << "Minion C++ prêt (threads Eigen : " << Eigen::nbThreads()
            << "), en attente de tâches sur " << url << "..." << std::endl;

  while (true) {
    cpr::Response get_res = cpr::Get(cpr::Url{url});
    if (get_res.status_code != 200) {
      std::cerr << "Erreur GET (" << get_res.status_code
                << ") : " << get_res.error.message << std::endl;
      break;
    }

    json data = json::parse(get_res.text);
    Task task(data);

    std::cout << "[Minion C++] Calcul de la tâche " << task.identifier
              << " (taille " << task.size << ")..." << std::endl;
    task.work();
    std::cout << "[Minion C++] Tâche " << task.identifier << " terminée en "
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