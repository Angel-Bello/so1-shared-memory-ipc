
#include <stdio.h>
#include <errno.h>

#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>

#include "ipc.h"

int main(void)
{
    int shmid;
    int semid;

    /* Buscar y eliminar SHM_A */
    shmid = shmget(
        SHM_A_KEY,
        sizeof(segmento_t),
        IPC_PERMISSIONS
    );

    if (shmid != -1) {
        if (shmctl(shmid, IPC_RMID, NULL) == -1) {
            perror("Error eliminando SHM_A");
        } else {
            printf("SHM_A eliminado.\n");
        }
    } else if (errno != ENOENT) {
        perror("Error buscando SHM_A");
    }

    /* Buscar y eliminar SHM_B */
    shmid = shmget(
        SHM_B_KEY,
        sizeof(segmento_t),
        IPC_PERMISSIONS
    );

    if (shmid != -1) {
        if (shmctl(shmid, IPC_RMID, NULL) == -1) {
            perror("Error eliminando SHM_B");
        } else {
            printf("SHM_B eliminado.\n");
        }
    } else if (errno != ENOENT) {
        perror("Error buscando SHM_B");
    }

    /* Buscar y eliminar semaforos */
    semid = semget(SEM_KEY, 2, IPC_PERMISSIONS);

    if (semid != -1) {
        if (semctl(semid, 0, IPC_RMID) == -1) {
            perror("Error eliminando semaforos");
        } else {
            printf("Semaforos eliminados.\n");
        }
    } else if (errno != ENOENT) {
        perror("Error buscando semaforos");
    }

    printf("Limpieza finalizada.\n");

    return 0;
}
