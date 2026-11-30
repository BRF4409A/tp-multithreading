Ce dépot concerne la mise en place d'une architecture avec pour objectif de faire faire des tâches à des "Minion" pour le "Boss" en utilisant le module multiprocessing de python. 

le fichier task.py créer la classe Taskqui génère un pb mathématique aléatoire. Càd 2 matrices a et b puis résout x dans a @ x = b dans work()
le fichier test_task.py fait un test unitaire qui vérifie le résultat de task.py
le fichier manager.py gère le serveur de QueuManager avec deux files partagées, task_queu pour les tâches qu'ikl reste à faire et result_queue la où les tâches sont envoyé après
le fichier minion.py récupère les tâches à faire puis une fois tréter, il les renvoie dans result_queue
le fichier boss.py créer les tâches à faire puis les envoie à task_queue. Ensuite il attend de recevoir 10 tâches dans result_queue


Pour lancer la commande il faut :
0 - (Option) Si première fois pour vérifier l'environnement :
    python -m uv run python -m unittest test_task.py
1 - ouvrir un terminal pour le serveur manager et exécuter : 
    python -m uv run python manager.py
2 - ouvrir un terminal pour chacun des clients minions et exécuter : 
    python -m uv run python minion.py
3 - ouvrir un terminal pour le client boss et executer pour chaque nouvelle demande : 
    python -m uv run python boss.py


Résultat :

Terminal 1 (Manager):
    > python -m uv run python manager.py
    QueueManager  127.0.0.1:50000

1 - Avec un seul Minion
    Le Boss envoie les tâches à faire et le Minion les traitent une par une en les renvoyant dans l'ordre d'arriver au Boss
    Exemple : 
        Terminal 2 (Minion):
        > python -m uv run python minion.py
        Minion prêt, en attente de tâches...
        Minion : Calcul de la tâche 0 de taille 2470 ...
        Minion : La tâche 0 est terminée en 0.243 s
        Minion : Calcul de la tâche 1 de taille 2184 ...
        Minion : La tâche 1 est terminée en 0.223 s
        Minion : Calcul de la tâche 2 de taille 1189 ...
        Minion : La tâche 2 est terminée en 0.185 s
        Minion : Calcul de la tâche 3 de taille 2088 ...
        Minion : La tâche 3 est terminée en 0.204 s
        Minion : Calcul de la tâche 4 de taille 961 ...
        Minion : La tâche 4 est terminée en 0.137 s
        Minion : Calcul de la tâche 5 de taille 1162 ...
        Minion : La tâche 5 est terminée en 0.040 s
        Minion : Calcul de la tâche 6 de taille 2073 ...
        Minion : La tâche 6 est terminée en 0.138 s
        Minion : Calcul de la tâche 7 de taille 815 ...
        Minion : La tâche 7 est terminée en 0.163 s
        Minion : Calcul de la tâche 8 de taille 574 ...
        Minion : La tâche 8 est terminée en 0.021 s
        Minion : Calcul de la tâche 9 de taille 1221 ...
        Minion : La tâche 9 est terminée en 0.113 s

        Terminal 3 (Boss):
        > python -m uv run python boss.py
        Boss : Envoi de 10 tâches...
        Boss : En attente des résultats des minions...
        Boss : Résultat reçu pour la tâche 0 (de taille 2470) en 0.243 s
        Boss : Résultat reçu pour la tâche 1 (de taille 2184) en 0.223 s
        Boss : Résultat reçu pour la tâche 2 (de taille 1189) en 0.185 s
        Boss : Résultat reçu pour la tâche 3 (de taille 2088) en 0.204 s
        Boss : Résultat reçu pour la tâche 4 (de taille 961) en 0.137 s
        Boss : Résultat reçu pour la tâche 5 (de taille 1162) en 0.040 s
        Boss : Résultat reçu pour la tâche 6 (de taille 2073) en 0.138 s
        Boss : Résultat reçu pour la tâche 7 (de taille 815) en 0.163 s
        Boss : Résultat reçu pour la tâche 8 (de taille 574) en 0.021 s
        Boss : Résultat reçu pour la tâche 9 (de taille 1221) en 0.113 s



2 - Avec X Minions
    Le Boss envoie les tâches à faire et les Minions traitent chacun une tâche dans l'ordre d'arrivée et les renvoient au Boss. Si une tâche est plus longue que les autres alors elle ne sera pas bloquante et les autres Minions peuvent continuer de répondre au Boss --> Le Boss peut recevoir les tâches dans le désordre
    Exemple : 
        Terminal 2 (Minion):
        > python -m uv run python minion.py
        Minion prêt, en attente de tâches...
        Minion : Calcul de la tâche 0 de taille 1987 ...
        Minion : La tâche 0 est terminée en 1.978 s
        Minion : Calcul de la tâche 3 de taille 470 ...
        Minion : La tâche 3 est terminée en 3.029 s
        Minion : Calcul de la tâche 4 de taille 2883 ...
        Minion : La tâche 4 est terminée en 7.037 s
        Minion : Calcul de la tâche 9 de taille 1514 ...
        Minion : La tâche 9 est terminée en 0.886 s

        Terminal 3 (Minion):
        > python -m uv run python minion.py
        Minion prêt, en attente de tâches...
        Minion : Calcul de la tâche 1 de taille 2456 ...
        Minion : La tâche 1 est terminée en 4.971 s
        Minion : Calcul de la tâche 6 de taille 817 ...
        Minion : La tâche 6 est terminée en 3.380 s
        Minion : Calcul de la tâche 8 de taille 2736 ...
        Minion : La tâche 8 est terminée en 4.510 s

        Terminal 4 (Minion):
        > python -m uv run python minion.py
        Minion prêt, en attente de tâches...
        Minion : Calcul de la tâche 2 de taille 1316 ...
        Minion : La tâche 2 est terminée en 4.991 s
        Minion : Calcul de la tâche 5 de taille 456 ...
        Minion : La tâche 5 est terminée en 1.449 s
        Minion : Calcul de la tâche 7 de taille 1885 ...
        Minion : La tâche 7 est terminée en 5.731 s

        Terminal 5 (Boss):
        > python -m uv run python boss.py
        Boss : Envoi de 10 tâches...
        Boss : En attente des résultats des minions...
        Boss : Résultat reçu pour la tâche 0 (de taille 1987) en 1.978 s
        Boss : Résultat reçu pour la tâche 3 (de taille 470) en 3.029 s
        Boss : Résultat reçu pour la tâche 2 (de taille 1316) en 4.991 s
        Boss : Résultat reçu pour la tâche 1 (de taille 2456) en 4.971 s
        Boss : Résultat reçu pour la tâche 5 (de taille 456) en 1.449 s
        Boss : Résultat reçu pour la tâche 6 (de taille 817) en 3.380 s
        Boss : Résultat reçu pour la tâche 4 (de taille 2883) en 7.037 s
        Boss : Résultat reçu pour la tâche 7 (de taille 1885) en 5.731 s
        Boss : Résultat reçu pour la tâche 9 (de taille 1514) en 0.886 s
        Boss : Résultat reçu pour la tâche 8 (de taille 2736) en 4.510 s



3 - Avec X Minions et 2 Boss en même temps
    Les Boss envoient les tâches à faire et les Minions traitent chacun une tâche dans l'ordre d'arrivée et les renvoient. Les Boss vont recevoir le résultat des tâches mais pas focément de celles qu'il a envoyées car ils piochent dans la meme result_queue.
    Exemple : 
        Terminal 2 (Minion):
        > python -m uv run python minion.py
        Minion prêt, en attente de tâches...
        Minion : Calcul de la tâche 0 de taille 2347 ...
        Minion : La tâche 0 est terminée en 6.711 s
        Minion : Calcul de la tâche 6 de taille 2352 ...
        Minion : La tâche 6 est terminée en 6.415 s
        Minion : Calcul de la tâche 9 de taille 600 ...
        Minion : La tâche 9 est terminée en 2.487 s
        Minion : Calcul de la tâche 1 de taille 1924 ...
        Minion : La tâche 1 est terminée en 4.081 s
        Minion : Calcul de la tâche 4 de taille 2924 ...
        Minion : La tâche 4 est terminée en 6.898 s
        Minion : Calcul de la tâche 7 de taille 2420 ...
        Minion : La tâche 7 est terminée en 6.204 s

        Terminal 3 (Minion):
        > python -m uv run python minion.py
        Minion prêt, en attente de tâches...
        Minion : Calcul de la tâche 1 de taille 848 ...
        Minion : La tâche 1 est terminée en 1.493 s
        Minion : Calcul de la tâche 3 de taille 853 ...
        Minion : La tâche 3 est terminée en 4.785 s
        Minion : Calcul de la tâche 4 de taille 2223 ...
        Minion : La tâche 4 est terminée en 4.140 s
        Minion : Calcul de la tâche 7 de taille 1592 ...
        Minion : La tâche 7 est terminée en 2.950 s
        Minion : Calcul de la tâche 0 de taille 2139 ...
        Minion : La tâche 0 est terminée en 6.435 s
        Minion : Calcul de la tâche 3 de taille 1831 ...
        Minion : La tâche 3 est terminée en 5.756 s
        Minion : Calcul de la tâche 6 de taille 2165 ...
        Minion : La tâche 6 est terminée en 5.358 s
        Minion : Calcul de la tâche 9 de taille 336 ...
        Minion : La tâche 9 est terminée en 1.900 s

        Terminal 4 (Minion):
        > python -m uv run python minion.py
        Minion prêt, en attente de tâches...
        Minion : Calcul de la tâche 2 de taille 2034 ...
        Minion : La tâche 2 est terminée en 6.405 s
        Minion : Calcul de la tâche 5 de taille 2409 ...
        Minion : La tâche 5 est terminée en 6.435 s
        Minion : Calcul de la tâche 8 de taille 2943 ...
        Minion : La tâche 8 est terminée en 6.701 s
        Minion : Calcul de la tâche 2 de taille 1777 ...
        Minion : La tâche 2 est terminée en 5.212 s
        Minion : Calcul de la tâche 5 de taille 1254 ...
        Minion : La tâche 5 est terminée en 3.872 s
        Minion : Calcul de la tâche 8 de taille 2285 ...
        Minion : La tâche 8 est terminée en 4.298 s

        Terminal 5 (Boss):
        > python -m uv run python boss.py
        Boss : Envoi de 10 tâches...
        Boss : En attente des résultats des minions...
        Boss : Résultat reçu pour la tâche 1 (de taille 848) en 1.493 s
        Boss : Résultat reçu pour la tâche 3 (de taille 853) en 4.785 s
        Boss : Résultat reçu pour la tâche 2 (de taille 2034) en 6.405 s
        Boss : Résultat reçu pour la tâche 0 (de taille 2347) en 6.711 s
        Boss : Résultat reçu pour la tâche 4 (de taille 2223) en 4.140 s
        Boss : Résultat reçu pour la tâche 6 (de taille 2352) en 6.415 s
        Boss : Résultat reçu pour la tâche 9 (de taille 600) en 2.487 s
        Boss : Résultat reçu pour la tâche 0 (de taille 2139) en 6.435 s
        Boss : Résultat reçu pour la tâche 3 (de taille 1831) en 5.756 s
        Boss : Résultat reçu pour la tâche 5 (de taille 1254) en 3.872 s

        Terminal 6 (Boss):
        > python -m uv run python boss.py
        Boss : Envoi de 10 tâches...
        Boss : En attente des résultats des minions...
        Boss : Résultat reçu pour la tâche 5 (de taille 2409) en 6.435 s
        Boss : Résultat reçu pour la tâche 7 (de taille 1592) en 2.950 s
        Boss : Résultat reçu pour la tâche 8 (de taille 2943) en 6.701 s
        Boss : Résultat reçu pour la tâche 1 (de taille 1924) en 4.081 s
        Boss : Résultat reçu pour la tâche 2 (de taille 1777) en 5.212 s
        Boss : Résultat reçu pour la tâche 4 (de taille 2924) en 6.898 s
        Boss : Résultat reçu pour la tâche 6 (de taille 2165) en 5.358 s
        Boss : Résultat reçu pour la tâche 9 (de taille 336) en 1.900 s
        Boss : Résultat reçu pour la tâche 8 (de taille 2285) en 4.298 s
        Boss : Résultat reçu pour la tâche 7 (de taille 2420) en 6.204 s