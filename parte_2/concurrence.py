import threading
import time

def tarefa(nome):
    print(f"Iniciando {nome}")
    time.sleep(2)
    print(f"Terminando {nome}")

t1 = threading.Thread(target=tarefa, args=("A",))
t2 = threading.Thread(target=tarefa, args=("B",))

t1.start()
t2.start()

t1.join()
t2.join()
