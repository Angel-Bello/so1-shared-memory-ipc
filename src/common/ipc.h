#ifndef IPC_H
#define IPC_H

#include <sys/types.h>

#define TAM 10

/* Identificadores de los segmentos compartidos */
#define SHM_A_KEY 0x534F4101
#define SHM_B_KEY 0x534F4201

/* Identificador del conjunto de semáforos */
#define SEM_KEY   0x534F4301

/* Índices de los semáforos */
#define SEM_A 0
#define SEM_B 1

#define IPC_PERMISSIONS 0660

/* Estructura almacenada en memoria compartida */
typedef struct {
    int valores[TAM];
    int cantidad;
} segmento_t;

/* Unión necesaria para utilizar semctl() */
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

#endif
