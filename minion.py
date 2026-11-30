from manager import QueueClient


class Minion(QueueClient):
    def run(self):
        print("Minion prêt, en attente de tâches...")
        while True:
            task = self.task_queue.get()
            print(
                f"Minion : Calcul de la tâche {task.identifier} de taille {task.size} ..."
            )
            task.work()
            print(
                f"Minion : La tâche {task.identifier} est terminée en {task.time:.3f} s"
            )
            self.result_queue.put(task)


if __name__ == "__main__":
    minion = Minion()
    minion.run()
