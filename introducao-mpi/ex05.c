#include <mpi.h>
#include <stdio.h>
int main(int argc, char** argv) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int vetor[4] = {1, 2, 3, 4};

    if (rank == 0) {
        for (int i = 0; i < 4; i++) {
            MPI_Send(&vetor[i], 1, MPI_INT, i + 1, 0, MPI_COMM_WORLD);
        }
    } else {
        int recebido;
        MPI_Recv(&recebido, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Processo %d recebeu: %d\n", rank, recebido);
    }

    MPI_Finalize();
    return 0;
}
