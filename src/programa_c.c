
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <unistd.h>

#include "ipc.h"

int main(void)
{
    int shmid_a, shmid_b;
    int semid;

    segmento_t *segmento_a;
    segmento_t *segmento_b;

    /* Crear u obtener los segmentos compartidos */
    shmid_a = shmget(
        SHM_A_KEY,
        sizeof(segmento_t),
        IPC_CREAT | IPC_PERMISSIONS
    );

    shmid_b = shmget(
        SHM_B_KEY,
        sizeof(segmento_t),
        IPC_CREAT | IPC_PERMISSIONS
    );

    if (shmid_a == -1 || shmid_b == -1) {
        perror("Error creando segmentos");
        return EXIT_FAILURE;
    }

    /* Asociar ambos segmentos */
    segmento_a = (segmento_t *)shmat(shmid_a, NULL, 0);
    segmento_b = (segmento_t *)shmat(shmid_b, NULL, 0);

    if (segmento_a == (void *)-1 ||
        segmento_b == (void *)-1) {
        perror("Error asociando memoria");
        return EXIT_FAILURE;
    }

    /* Inicializar estructuras */
    memset(segmento_a, 0, sizeof(segmento_t));
    memset(segmento_b, 0, sizeof(segmento_t));

    /* Crear conjunto de dos semaforos */
    semid = semget(
        SEM_KEY,
        2,
        IPC_CREAT | IPC_PERMISSIONS
    );

    if (semid == -1) {
        perror("Error creando semaforos");
        return EXIT_FAILURE;
    }

    /* Ambos semaforos comienzan en cero */
    union semun argumento;

    argumento.val = 0;

    if (semctl(semid, SEM_A, SETVAL, argumento) == -1 ||
        semctl(semid, SEM_B, SETVAL, argumento) == -1) {
        perror("Error inicializando semaforos");
        return EXIT_FAILURE;
    }

    printf("=== PROGRAMA C ===\n");
    printf("PID: %d\n", getpid());

    printf("Segmentos compartidos inicializados.\n");
    printf("Esperando a los productores A y B...\n");

    /*
     * Esperar ambas señales.
     * Cada operacion resta uno a su semaforo.
     * semop ejecuta ambas operaciones atomicamente.
     */
    struct sembuf operaciones[2] = {
        {
            .sem_num = SEM_A,
            .sem_op = -1,
            .sem_flg = 0
        },
        {
            .sem_num = SEM_B,
            .sem_op = -1,
            .sem_flg = 0
        }
    };

    int resultado;

    do {
        resultado = semop(semid, operaciones, 2);
    } while (resultado == -1 && errno == EINTR);

    if (resultado == -1) {
        perror("Error esperando productores");
        return EXIT_FAILURE;
    }

    printf("\nAmbos productores terminaron.\n");

    /* Verificar integridad de los datos */
    if (segmento_a->cantidad != TAM ||
        segmento_b->cantidad != TAM) {
        fprintf(stderr, "Error: datos incompletos.\n");
        return EXIT_FAILURE;
    }

    printf("\n=== RESULTADOS ===\n");

    for (int i = 0; i < TAM; i++) {
        int suma =
            segmento_a->valores[i] +
            segmento_b->valores[i];

        printf(
            "%d + %d = %d\n",
            segmento_a->valores[i],
            segmento_b->valores[i],
            suma
        );
    }

    /* Desasociar memoria */
    shmdt(segmento_a);
    shmdt(segmento_b);

    /* Eliminar segmentos IPC */
    shmctl(shmid_a, IPC_RMID, NULL);
    shmctl(shmid_b, IPC_RMID, NULL);

    /* Eliminar conjunto de semaforos */
    semctl(semid, 0, IPC_RMID);

    printf("\nRecursos IPC liberados.\n");

    return EXIT_SUCCESS;
}
