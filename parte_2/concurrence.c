#include <stdio.h>
#include <pthread.h>

void* tarefa(void* arg) {
    int numero = *(int*)arg;

    for (int i = 0; i < 5; i++) {
        printf("Thread %d executando\n", numero);
    }

    return NULL;
}

int main() {
    pthread_t t1, t2;

    int n1 = 1, n2 = 2;

    pthread_create(&t1, NULL, tarefa, &n1);
    pthread_create(&t2, NULL, tarefa, &n2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}
