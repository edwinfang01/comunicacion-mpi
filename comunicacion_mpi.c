#include <mpi.h>   // Incluye las definiciones de la biblioteca MPI
#include <stdio.h> // Para funciones de entrada/salida

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv); // Línea 1: Inicia el entorno paralelo

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank); // Línea 2: Obtiene el ID del proceso
    MPI_Comm_size(MPI_COMM_WORLD, &size); // Línea 3: Obtiene el total de procesos

    if (rank == 0) { // Bloque para el Proceso Maestro (0)
        int valor = 100; // Define la variable con el valor solicitado
        // Envía el valor al proceso 1. Argumentos: (dirección, cantidad, tipo, destino, etiqueta, comunicador)
        MPI_Send(&valor, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
        printf("Proceso 0 envió el valor %d al proceso 1\n", valor);
    } 
    else if (rank == 1) { // Bloque para el Proceso Receptor (1)
        int recibido;
        // Recibe del proceso 0. Argumentos: (dirección, cantidad, tipo, origen, etiqueta, comunicador, estado)
        MPI_Recv(&recibido, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Proceso 1 recibió el valor %d del proceso 0\n", recibido);
    }

    MPI_Finalize(); // Finaliza el entorno MPI
    return 0;
}