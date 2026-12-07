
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
    shmid = shmget(SHM_B_KEY, sizeof(segmento_t), IPC_PERMISSIONS);

    if (shmid == -1) {
        perror("Error al localizar SHM_B");
        return EXIT_FAILURE;
    }

    /* Asociar memoria compartida */
    segmento = (segmento_t *)shmat(shmid, NULL, 0);

    if (segmento == (void *)-1) {
        perror("Error en shmat");
        return EXIT_FAILURE;
    }

    /* Generar diez números impares */
    for (int i = 0; i < TAM; i++) {
        segmento->valores[i] = 2 * i + 1;
    }

    segmento->cantidad = TAM;

    printf("=== PROGRAMA B ===\n");
    printf("PID: %d\n", getpid());
    printf("Numeros impares escritos:\n");

    for (int i = 0; i < TAM; i++) {
        printf("%d ", segmento->valores[i]);
    }

    printf("\n");

    /* Desasociar memoria */
    if (shmdt(segmento) == -1) {
        perror("Error en shmdt");
        return EXIT_FAILURE;
    }

    /* Localizar semaforos */
    semid = semget(SEM_KEY, 2, IPC_PERMISSIONS);

    if (semid == -1) {
        perror("Error al localizar semaforos");
        return EXIT_FAILURE;
    }

    /* Notificar que B termino */
    struct sembuf operacion = {
        .sem_num = SEM_B,
        .sem_op = 1,
        .sem_flg = 0
    };

    if (semop(semid, &operacion, 1) == -1) {
        perror("Error al notificar SEM_B");
        return EXIT_FAILURE;
    }

    printf("B notifico que termino.\n");

    return EXIT_SUCCESS;
}
