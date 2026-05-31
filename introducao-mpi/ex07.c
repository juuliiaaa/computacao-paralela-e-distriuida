#include <mpi.h>
#include <stdio.h>
int main(int argc, char** argv) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int vetor[4] = {1, 2, 3, 4};
    int escalar = 2;
    int resultado[4];

    if (rank == 0) {
        for (int i = 0; i < 4; i++) {
            MPI_Send(&vetor[i], 1, MPI_INT, i + 1, 0, MPI_COMM_WORLD);
        }
        for (int i = 0; i < 4; i++) {
            MPI_Recv(&resultado[i], 1, MPI_INT, i + 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        printf("Vetor resultante:");
        for (int i = 0; i < 4; i++) printf(" %d", resultado[i]);
        printf("\n");
    } else {
        int val;
        MPI_Recv(&val, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        val *= escalar;
        MPI_Send(&val, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}