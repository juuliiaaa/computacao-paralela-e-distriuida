#include <mpi.h>
#include <stdio.h>
int main(int argc, char** argv) {
    int rank;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    int vetor[5] = {10, 20, 30, 40, 50};

    if (rank == 0) {
        MPI_Send(vetor, 5, MPI_INT, 1, 0, MPI_COMM_WORLD);
    } else if (rank == 1) {
        int recebido[5];
        MPI_Recv(recebido, 5, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Processo 1 recebeu:");
        for (int i = 0; i < 5; i++) printf(" %d", recebido[i]);
        printf("\n");
    }

    MPI_Finalize();
    return 0;
}
