#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char** argv) {
    int rank, size;
    const int TOTAL_NUMBERS = 1000;
    int *numbers = NULL;
    int local_sum = 0;
    int global_sum = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Each process will handle a chunk of the total
    int chunk_size = TOTAL_NUMBERS / size;
    int *sub_numbers = (int *)malloc(sizeof(int) * chunk_size);

    if (rank == 0) {
        // Root process initializes the array
        numbers = (int *)malloc(sizeof(int) * TOTAL_NUMBERS);
        srand(time(NULL));
        printf("Generating 1000 random numbers...\n");
        for (int i = 0; i < TOTAL_NUMBERS; i++) {
            numbers[i] = rand() % 100; // Random numbers between 0-99
        }
    }

    // Distribute the data to all processes
    MPI_Scatter(numbers, chunk_size, MPI_INT, sub_numbers, 
                chunk_size, MPI_INT, 0, MPI_COMM_WORLD);

    // Each process computes its local sum
    for (int i = 0; i < chunk_size; i++) {
        local_sum += sub_numbers[i];
    }

    // Collect all local sums and add them up at the root
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("Total Sum of 1000 numbers: %d\n", global_sum);
        free(numbers);
    }

    free(sub_numbers);
    MPI_Finalize();
    return 0;
}
