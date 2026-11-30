from multiprocessing.managers import BaseManager
from queue import Queue

# Config réseau partagée
HOST = "127.0.0.1"
PORT = 50000
AUTHKEY = b"secret"
# Les deux files partagées sur le serveur
task_queue = Queue()
result_queue = Queue()


def get_task_queue():
    return task_queue


def get_result_queue():
    return result_queue


class QueueManager(BaseManager):
    pass


class QueueClient:
    def __init__(self, host=HOST, port=PORT, authkey=AUTHKEY):
        QueueManager.register("get_task_queue")
        QueueManager.register("get_result_queue")

        self.manager = QueueManager(address=(host, port), authkey=authkey)
        self.manager.connect()

        self.task_queue = self.manager.get_task_queue()
        self.result_queue = self.manager.get_result_queue()


if __name__ == "__main__":
    QueueManager.register("get_task_queue", callable=get_task_queue)
    QueueManager.register("get_result_queue", callable=get_result_queue)

    manager = QueueManager(address=(HOST, PORT), authkey=AUTHKEY)
    server = manager.get_server()
    print(f"QueueManager  {HOST}:{PORT}")
    server.serve_forever()
