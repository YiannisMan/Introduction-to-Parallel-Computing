#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <mpi.h>

// 21390126 IOANNIS MANTZAKOS

// THE PDF FILE OF THE ZIP CONTAINS THE DETAILED EXPLANATION OF THE CODE

// TASK A
int isDiagonallyDominant(int *array_A,int num,int N,int rank,int size) {
    int i,j;
    int sum = 0; // Initializing sum of the values outside the diagonal
    int index = 0; // Initializing index, this variable helps us to pass the values of the 1D array which was passed into the function to a 2D array (local_array)

    int rows = N/size; // Finding the number of rows the local_array of each processor is going to have
    int columns = num/rows; // Finding the number of columns the local_array of each processor is going to have
    int local_array[rows][columns]; // Initializing local_array, the array each processor is given to caclulate

    for(i=0; i < rows; i++) {
        for(j=0; j < columns; j++) {
            local_array[i][j] = array_A[index]; // Passing the values of the 1D array which was passed into the function to a 2D array
            index++;
        }
    }

    for(i=0; i < rows; i++) {
        for(j=0; j < columns; j++) {
            if((rank * rows) + i != j) { // Examplanation of the if statement is at the PDF file in detail
                sum = sum + abs(local_array[i][j]); // Sum of the values outside the diagonal
            } 
        }
        if(abs(local_array[i][(rank * rows) + i]) <= sum) {
            return 0; // This means that the local_array is not Diagonally Dominant, so the Array A
        }
        sum = 0; // Resetting the sum variable
    }
    return 1; // This means that the local_array is Diagonally Dominant
}

// TASK B
int max(int *array_A,int num,int N,int rank,int size) {
    
    int i,j;
    int index = 0; // Explained at isDiagonallyDominant function

    int rows = N/size; // Explained at isDiagonallyDominant function
    int columns = num/rows; // Explained at isDiagonallyDominant function
    int local_array[rows][columns]; // Explained at isDiagonallyDominant function

    for(i=0; i < rows; i++) {
        for(j=0; j < columns; j++) {
            local_array[i][j] = array_A[index];
            index++;
        }
    }

    int max = local_array[0][0]; // Initializing max variable with the first value of the 2D array 
    for(i=0; i < rows; i++) {
        for(j=0; j < columns; j++) {
            if((rank * rows) + i == j) { // Finding the maximum value of the local_array only at the diagonal slots
                if(max < abs(local_array[i][j])) {
                    max = abs(local_array[i][j]);
                }
            } 
        }
    }

    return max; // Returning the maximum value of the local_array
}

// TASK C
int *build(int *array_A,int num,int N,int rank,int size,int maximum) {
    
    int i,j;
    int index = 0; // Explained at isDiagonallyDominant function

    int rows = N/size; // Explained at isDiagonallyDominant function
    int columns = num/rows; // Explained at isDiagonallyDominant function
    int local_array[rows][columns]; // Explained at isDiagonallyDominant function

    for(i=0; i < rows; i++) {
        for(j=0; j < columns; j++){
            local_array[i][j] = array_A[index];
            index++;
        }
    }

    int *local_B; // Creating the local_B array which we are going to return to the main function
    local_B = (int*) malloc(num*sizeof(int));
    if(local_B == NULL) {
        printf("ERROR: Memory allocation failed!!!");
        MPI_Abort(MPI_COMM_WORLD, 1); 
    }

    for(i=0; i < rows; i++) {
        for(j=0; j < columns; j++) {
            if((rank * rows) + i != j) {
                local_array[i][j] = maximum - abs(local_array[i][j]); // The slots outside the diagonal are filled with the following substraction
            }
            else {
                local_array[i][j] = maximum; // Diagonal's slots are filled with the maximum value of array A
            } 
        }
    }

    for(i=0; i < rows; i++) {
        for(j=0; j < columns; j++) {
            local_B[i * N + j] = local_array[i][j]; // Passing local's array values to the 1D local_b array
        }
    }

    return local_B; // Returning the local_B array
}

// TASK D
int min(int *array_B, int num, int N, int rank, int size) {
    int i,j;
    int index = 0; // Explained at isDiagonallyDominant function

    int rows = N/size; // Explained at isDiagonallyDominant function
    int columns = num/rows; // Explained at isDiagonallyDominant function
    int local_array[rows][columns]; // Explained at isDiagonallyDominant function

    for(i=0; i < rows; i++) {
        for(j=0; j < columns; j++) {
            local_array[i][j] = array_B[index];
            index++;
        }
    }

    int min = local_array[0][0]; // Initializing min variable with the first value of the 2D array 
    for(i=0; i < rows; i++) {
        for(j=0; j < columns; j++) {
            if(min > abs(local_array[i][j])) { // Finding the minimum value of the local_array
                min = abs(local_array[i][j]);
            }
        }
    }

    return min; // Returning the minimum value of the local_array
}

int main(int argc, char **argv) {

    int rank,size,N,num,maximum;
    int *idd_res,*max_res,*B_res,*min_res;
   
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Status status;


    if(size < 1) {
        printf("ERROR: More processors are needed!!!");
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    if(rank == 0) {
        do {
            printf("========================================\n");
            printf("Enter dimensions of Array A: ");
            scanf("%d", &N);

            if (N > 0) {
                break;
            }
        } while (1);
    }

    MPI_Bcast(&N,1,MPI_INT,0,MPI_COMM_WORLD); // We Broadcast N variable so each processor is familiar with it

    int *A; // Initializing array A 
    A = (int*) malloc(N*N*sizeof(int));
    if(A == NULL) {
        printf("ERROR: Memory allocation failed!!!");
        MPI_Abort(MPI_COMM_WORLD, 1); 
    }

    if(rank == 0) {
        int i,j;

        printf("========================================\n");
        printf("Enter values of Array A!\n");

        for(i=0; i < N; i++) {
            for(j=0; j < N; j++) {
                scanf("%d",&A[i * N + j]);
            }
        }
    }

    num = N*N/size; //num = the amount of slots we are going to have in each sub-array of each process

    int *array_A; // Initializing matrix array_A 
    array_A = (int*) malloc(num*sizeof(int)); // num slots because num is he amount of slots we are going to have in each sub-array of each process
    if(array_A == NULL) {
        printf("ERROR: Memory allocation failed!!!");
        MPI_Abort(MPI_COMM_WORLD, 1); 
    }

    MPI_Scatter(A,num,MPI_INT,array_A,num,MPI_INT,0, MPI_COMM_WORLD); // Splitting the A array to each processor as array_A

    if(rank == 0) {
        idd_res = (int*) malloc(size*sizeof(int)); // idd_res array collects the result of each processor regarding task A of the program in rank 0 so after are shown at rank 0 as requested
        if(idd_res == NULL) {
            printf("ERROR: Memory allocation failed!!!");
            MPI_Abort(MPI_COMM_WORLD, 1); 
        }
    }

    int res_matrix = isDiagonallyDominant(array_A,num,N,rank,size); // res_matrix array collects the result of each processor regarding task A of the program
    MPI_Barrier(MPI_COMM_WORLD);
    MPI_Gather(&res_matrix,1,MPI_INT,idd_res,1,MPI_INT,0,MPI_COMM_WORLD); // Gathering the results of res_matrix array of each processor to idd_res

    if(rank == 0) {
        int i;
        for(i=0; i < size; i++) {
            if(idd_res[i] == 0) { // If statement is true, means that Array A is not Diagonally Dominant
                printf("========================================\n");
                printf("No \n");
                printf("========================================\n");
                exit(1);
            }
        }
        printf("========================================\n");
        printf("Yes \n"); // Array A is Diagonally Dominant
    }

    if(rank == 0) {
        max_res = (int*) malloc(size*sizeof(int)); // max_res array collects the result of each processor regarding task B of the program in rank 0 so after are shown at rank 0 as requested
        if(max_res == NULL) {
            printf("ERROR: Memory allocation failed!!!");
            MPI_Abort(MPI_COMM_WORLD, 1); 
        }
    }

    int m = max(array_A,num,N,rank,size); // Variable m collects the result of each processor regarding task B of the program
    MPI_Barrier(MPI_COMM_WORLD);
    MPI_Gather(&m,1,MPI_INT,max_res,1,MPI_INT,0,MPI_COMM_WORLD); // Gathering the results of the maximum value of each processor to max_res

    if(rank == 0) {
        int i;

        int maxi = max_res[0];
        for(i=0; i < size; i++) {
            if(max_res[i] > maxi) { // Finding the maximum value of each proceesor, in order to find the maximum value of Array A
                maxi = max_res[i];
            }
        }
        printf("========================================\n");
        printf("Maximum value of the Array A is: %d\n", maxi);
        maximum = maxi;
    }

    MPI_Bcast(&maximum,1,MPI_INT,0,MPI_COMM_WORLD); // We Broadcast maximum variable so each processor is familiar with it because we are going to use it for Task C of the program

    if(rank == 0) {
        B_res = (int*) malloc(N*N*sizeof(int)); // B_res array collects the sub-array B of each processor regarding task C of the program in rank 0 so after are shown at rank 0 as requested
        if(B_res == NULL) {
            printf("ERROR: Memory allocation failed!!!");
            MPI_Abort(MPI_COMM_WORLD, 1); 
        }
    }

    int *B; 
    B = (int*) malloc(num*sizeof(int)); // num slots because num is he amount of slots we are going to have in each sub-array of each process
    if(B == NULL) {
        printf("ERROR: Memory allocation failed!!!");
        MPI_Abort(MPI_COMM_WORLD, 1); 
    }

    B = build(array_A,num,N,rank,size,maximum); // B array collects the sub-array B of each processor regarding task C of the program
    MPI_Barrier(MPI_COMM_WORLD);
    MPI_Gather(B,num,MPI_INT,B_res,num,MPI_INT,0,MPI_COMM_WORLD); // Gathering the results of B array of each processor to B_res

    if(rank == 0) {
        int i,j;
        printf("========================================\n");
        printf("Array B is the following!!!\n\n");
        for(i=0; i < N; i++) {
            for(j=0; j < N; j++) {
                printf("%d ",B_res[i * N + j]); // Printning Array B
            }
            printf("\n");
        }
    }

    int *array_B;
    array_B = (int*) malloc(num*sizeof(int)); // num slots because num is he amount of slots we are going to have in each sub-array of each process
    if(array_B == NULL) {
        printf("ERROR: Memory allocation failed!!!");
        MPI_Abort(MPI_COMM_WORLD, 1); 
    }

    MPI_Scatter(B_res,num,MPI_INT,array_B,num,MPI_INT,0, MPI_COMM_WORLD); // Splitting the B_res array to each processor as array_B

    if(rank == 0) {
        min_res = (int*) malloc(size*sizeof(int)); // min_res array collects the result of each processor regarding task D of the program in rank 0 so after are shown at rank 0 as requested
        if(min_res == NULL) {
            printf("ERROR: Memory allocation failed!!!");
            MPI_Abort(MPI_COMM_WORLD, 1); 
        }
    }

    int minimum = min(array_B,num,N,rank,size); // Variable minimum collects the result of each processor regarding task D of the program
    MPI_Barrier(MPI_COMM_WORLD);
    MPI_Gather(&minimum,1,MPI_INT,min_res,1,MPI_INT,0,MPI_COMM_WORLD); // Gathering the results of the minimum value of each processor to min_res

    if(rank == 0) {
        int i,j;
        int row = 0;
        int column = 0;

        int mini = min_res[0];
        for(i=0; i < size; i++) {
            if(min_res[i] < mini) { // Finding the maximum value of each proceesor, in order to find the minimum value of Array B
                mini = min_res[i];
            }
        }

        for(i=0; i < N; i++) {
            for(j=0; j < N; j++) {
                if(mini == B_res[i * N + j]) { // Finding minimum's value coordinates of Array B
                    row = i;
                    column = j;
                }
            }
        }
        printf("========================================\n");
        printf("Minimum value of the Array B is: %d\n", mini);
        printf("It belongs at (Row,Column): (%d,%d)\n", row, column);
        printf("NOTE: The coordinates start at (0,0) ;)\n");
        printf("========================================\n");
    }

    // Freeing up all dynamiclly allocated memories
    free(A);
    free(array_A);
    free(idd_res);
    free(B);
    free(B_res);
    free(min_res);
    free(array_B);

    MPI_Finalize();
}