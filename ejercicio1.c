#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_SIZE 10000

int main(int argc, char *argv[]) {
    int rank, size;
    float A[ARRAY_SIZE], B[ARRAY_SIZE];
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    // Verificar que tenemos exactamente 2 procesos
    if (size != 2) {
        if (rank == 0) {
            printf("Este programa requiere exactamente 2 procesos. Se encontraron %d procesos.\n", size);
        }
        MPI_Finalize();
        return 1;
    }
    
    // Inicializar arreglo A con el rank del proceso
    for (int i = 0; i < ARRAY_SIZE; i++) {
        A[i] = (float)rank;
    }
    
    // Determinar el proceso compañero
    int partner = (rank == 0) ? 1 : 0;
    
    // Enviar arreglo A al proceso compañero y recibir en B
    MPI_Send(A, ARRAY_SIZE, MPI_FLOAT, partner, 0, MPI_COMM_WORLD);
    MPI_Recv(B, ARRAY_SIZE, MPI_FLOAT, partner, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    
    // Imprimir resultado
    printf("I am process ranked %d and I have received b[0] = %.0f\n", rank, B[0]);
    
    MPI_Finalize();
    return 0;
}

/*
Compilación y ejecución:
mpicc ejercicio1.c -o ejercicio1
mpirun -np 2 ./ejercicio1
*/
