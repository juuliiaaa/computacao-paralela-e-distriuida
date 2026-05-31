#include <mpi.h>
#include <stdio.h>
int main(int argc, char** argv) {
    int rank;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    int valor = 0;

    for (int rodada = 1; rodada <= 10; rodada++) {
        if (rank == 0) {
            MPI_Send(&valor, 1, MPI_INT, 1, rodada, MPI_COMM_WORLD);
            MPI_Recv(&valor, 1, MPI_INT, 1, rodada, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            printf("Rodada %d: processo 0 recebeu %d\n", rodada, valor);
        } else if (rank == 1) {
            MPI_Recv(&valor, 1, MPI_INT, 0, rodada, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            valor += 1;
            MPI_Send(&valor, 1, MPI_INT, 0, rodada, MPI_COMM_WORLD);
        }
    }

    MPI_Finalize();
    return 0;
}
