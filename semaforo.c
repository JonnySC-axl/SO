#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>   
#include <unistd.h>

/*
    tamanio de buffer el cual sera de 5 (espacios para poder utilizar)
    items: cantidad de elementos a crear el productor y cuantos consumira 
    el consumidor
*/
#define TAM_BUFFER 5
#define ITEMS      10

/*
    variables globales de tipo semaphore (sem_)
*/
sem_t vacios;   
sem_t llenos;   
sem_t mutex;    

/*
    inicializamos en 0 los valores, mientras que buffer otoma el tamanio del define
*/
int buffer[TAM_BUFFER];
int entrada = 0;   
int salida  = 0;   

void *productor(void *arg)
{
    for (int i = 1; i <= ITEMS; i++) {
        int item = i * 10;

        /*
            vacios va restando espacios conforme se vaya llenando siempre que sea
            mayor que 0, si es igual a 0, el buffer esta llenoy el productor se duerme

            mutex pide el turno para usar el buffer 
            si mutex vale 1 lo coloca en 0 y pasa a la seccion critica 
            si vale 0 el consumidor esta adentro y el productor espera a que 
            salga
        */
        sem_wait(&vacios);   
        sem_wait(&mutex);    

        /*
            Se guarda el item en la posicion actual 
            muestra el valor y donde se guardo 
            avanza a la siguiente posicion 
        */
        buffer[entrada] = item;
        printf("Productor -> produjo %3d en posicion %d\n", item, entrada);
        entrada = (entrada + 1) % TAM_BUFFER;

        /*
            mutex devuelve el turno pasando de 0 a 1 
            suma 1 a llenos, avisa al consumidor que hay un dato nuevo 
        */
        sem_post(&mutex);  
        sem_post(&llenos); 

        //espera 0.1s
        usleep(100000);  
    }
    return NULL;
}


void *consumidor(void *arg)
{
    /*
        el consumidor repite 10 veces: espera a que haya al menos un dat, 
        pide su turno, lee el dato de la posicion salida, avanza salida, 
        devuelve el turno y avisa que se llevo un espacio vacio
    */
    for (int i = 1; i <= ITEMS; i++) {
        sem_wait(&llenos);  
        sem_wait(&mutex);    
        
        /*
            guarda el valor que se encuentra en la posicion del idx 

        */
        int item = buffer[salida];
        printf("Consumidor <- consumio %3d de posicion %d\n", item, salida);
        salida = (salida + 1) % TAM_BUFFER;
        
        /*
            mutex libera el turno 
            vacio suma 1 a vacios, avisa al productor que se libero un espacio
        */
        sem_post(&mutex);    
        sem_post(&vacios);   

        //espera 0.25s
        usleep(250000);      
    }
    return NULL;
}


int main(void)
{
    //variables de tipo thread, para priductor y consumidor 
    pthread_t hiloProd, hiloCons;

    //llamadas a funcion, que inicializa cada semaforo con su valor inicial
    sem_init(&vacios, 0, TAM_BUFFER);
    sem_init(&llenos, 0, 0);
    sem_init(&mutex,  0, 1);

    //se crean los hilos y empiezan a ejecutarse de manera inmediata 
    pthread_create(&hiloProd, NULL, productor,  NULL);
    pthread_create(&hiloCons, NULL, consumidor, NULL);

    //main espera a que cada hilo termine
    pthread_join(hiloProd, NULL);
    pthread_join(hiloCons, NULL);

    //destruye los semaforos, liberando todos los recursos que reservo para cada uno
    sem_destroy(&vacios);
    sem_destroy(&llenos);
    sem_destroy(&mutex);

    return 0;
}