
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <unistd.h>

#include "ipc.h"

int main(void)
{
    int shmid;
    int semid;

    segmento_t *segmento;

    /* Obtener el segmento creado por C */
    shmid = shmget(SHM_A_KEY, sizeof(segmento_t), IPC_PERMISSIONS);

    if (shmid == -1) {
        perror("Error al localizar SHM_A");
        return EXIT_FAILURE;
    }

    /* Asociar el segmento a nuestro espacio virtual */
    segmento = (segmento_t *)shmat(shmid, NULL, 0);

    if (segmento == (void *)-1) {
        perror("Error en shmat");
        return EXIT_FAILURE;
    }

    /* Generar diez números pares */
    for (int i = 0; i < TAM; i++) {
        segmento->valores[i] = 2 * (i + 1);
    }

    segmento->cantidad = TAM;

    printf("=== PROGRAMA A ===\n");
    printf("PID: %d\n", getpid());
    printf("Numeros pares escritos:\n");

    for (int i = 0; i < TAM; i++) {
        printf("%d ", segmento->valores[i]);
    }

    printf("\n");

    /* Desasociar memoria */
    if (shmdt(segmento) == -1) {
        perror("Error en shmdt");
        return EXIT_FAILURE;
    }

    /* Localizar el conjunto de semaforos */
    semid = semget(SEM_KEY, 2, IPC_PERMISSIONS);

    if (semid == -1) {
        perror("Error al localizar semaforos");
        return EXIT_FAILURE;
    }

    /* Notificar que A termino de escribir */
    struct sembuf operacion = {
        .sem_num = SEM_A,
        .sem_op = 1,
        .sem_flg = 0
    };

    if (semop(semid, &operacion, 1) == -1) {
        perror("Error al notificar SEM_A");
        return EXIT_FAILURE;
    }

    printf("A notifico que termino.\n");

    return EXIT_SUCCESS;
}

