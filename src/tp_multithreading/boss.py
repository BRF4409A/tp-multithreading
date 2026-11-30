from tp_multithreading.manager import QueueClient
from tp_multithreading.task import Task


class Boss(QueueClient):
    def run(self, num_tasks=10):
        print(f"Boss : Envoi de {num_tasks} tâches...")
        for i in range(num_tasks):
            task = Task(identifier=i)
            self.task_queue.put(task)

        print("Boss : En attente des résultats des minions...")
        for _ in range(num_tasks):
            result = self.result_queue.get()
            print(
                f"Boss : Résultat reçu pour la tâche {result.identifier} "
                f"(de taille {result.size}) en {result.time:.3f} s"
            )


if __name__ == "__main__":
    boss = Boss()
    boss.run(num_tasks=10)
