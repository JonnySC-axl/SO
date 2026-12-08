#include <semaphore.h>

// Declarar
sem_t vacios;
sem_t llenos;
sem_t mutex;

// Inicializar: sem_init(&semaforo, pshared, valor_inicial)
sem_init(&vacios, 0, TAM_BUFFER);
sem_init(&llenos, 0, 0);
sem_init(&mutex,  0, 1);

// P (wait): espera si vale 0, si no resta 1
sem_wait(&vacios);
sem_wait(&mutex);

// V (post): suma 1 o despierta a un hilo que espera
sem_post(&mutex);
sem_post(&llenos);

// Destruir
sem_destroy(&vacios);
sem_destroy(&llenos);
sem_destroy(&mutex);