#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    int rank, size, N;
    int token = 1;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if(rank ==0){
        printf("Valor N: \n");
        fflush(stdout);
        scanf("%d", &N);
    }

    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    for(int i = 0; i < N; i ++){

        int target = i % size;

        if(rank != 0){
            MPI_Recv(&token, 1, MPI_INT, rank -1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }

        if(rank == target){
            printf("Processo %d: %d\n", rank, i);
            fflush(stdout);
        }

        if(rank != size -1){
            MPI_Send(&token, 1, MPI_INT, rank +1, 0, MPI_COMM_WORLD);
        } else {
            MPI_Send(&token, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
        }

        MPI_Barrier(MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}