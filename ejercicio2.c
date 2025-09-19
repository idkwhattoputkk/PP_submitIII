#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int rank, size;
    int value;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    // Solo el proceso 0 inicializa la variable
    if (rank == 0) {
        value = 47;
        // Calcular el cuadrado
        value = value * value;  // 47² = 2209
    }
    
    // Broadcast del valor desde el proceso 0 a todos los demás
    MPI_Bcast(&value, 1, MPI_INT, 0, MPI_COMM_WORLD);
    
    // Cada proceso imprime el valor recibido
    printf("Proceso %d recibió el valor: %d\n", rank, value);
    
    MPI_Finalize();
    return 0;
}

/*
Compilación y ejecución:
mpicc ejercicio2.c -o ejercicio2
mpirun -np 4 ./ejercicio2
*/
