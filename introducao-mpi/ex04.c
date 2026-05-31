#include <mpi.h>
#include <stdio.h>
int main(int argc, char** argv) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int valor;
    int proximo = (rank + 1) % size;
    int anterior = (rank - 1 + size) % size;

    if (rank == 0) {
        valor = 1;
        MPI_Send(&valor, 1, MPI_INT, proximo, 0, MPI_COMM_WORLD);
        MPI_Recv(&valor, 1, MPI_INT, anterior, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Processo 0 recebeu valor final: %d\n", valor);
    } else {
        MPI_Recv(&valor, 1, MPI_INT, anterior, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Send(&valor, 1, MPI_INT, proximo, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
