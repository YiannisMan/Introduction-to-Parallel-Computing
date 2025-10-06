#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <math.h>

// 21390126 IOANNIS MANTZAKOS

// THE PDF FILE OF THE ZIP CONTAINS THE DETAILED EXPLANATION OF THE CODE

float question_a(int matrix[],int amount,int prev,int next,int rank,int size,MPI_Status status){

    float res_a = 0;
    int tmp_res = 0;
    int tag2 = 20;

    for(prev; prev <= next; prev++){
        tmp_res = tmp_res + matrix[prev]; //sum of sub-array
    }

    MPI_Send(&tmp_res, 1, MPI_INT, 0, tag2, MPI_COMM_WORLD); //sending each sub-array
    
    if(rank == 0) {
        int tmp_result_a;

        for(int i = 0; i < size; i++) {
            MPI_Recv(&tmp_result_a, 1, MPI_INT, i, tag2, MPI_COMM_WORLD, &status); // recieving each sub-array
            res_a = res_a + tmp_result_a; // overal sum of each sub-array
        }

        res_a = res_a / amount; // final result of Question A

        printf("=======================\n");
        printf("Result of Question A: %f \n", res_a);

        for(int i = 0; i < size; i++) {
            MPI_Send(&res_a, 1, MPI_FLOAT, i, tag2, MPI_COMM_WORLD); // sending the final result to all processes
        }
    }

    MPI_Recv(&res_a, 1, MPI_FLOAT, 0, tag2, MPI_COMM_WORLD, &status); // all processes receive the final result

    return res_a;
}

int question_b(int matrix[],int amount,int prev,int next,int rank,int size,MPI_Status status){

    int res_b = 0;
    int tmp_res = matrix[next];
    int tag3 = 30;

    for(prev; prev <= next; prev++){
        if(tmp_res < matrix[prev]){
            tmp_res = matrix[prev]; // finding the maximum value of each sub-array
        }
    }

    MPI_Send(&tmp_res, 1, MPI_INT, 0, tag3, MPI_COMM_WORLD); // sending the maximun value of each sub array

    if(rank == 0) {
        int tmp_result;

        for(int i = 0; i < size; i++) {
            MPI_Recv(&tmp_result, 1, MPI_INT, i, tag3, MPI_COMM_WORLD, &status); // receiving he maximun value of each sub array
            
            if(res_b < tmp_result) {
                res_b = tmp_result; // the maximum value of all sub-arrays 
            }
        }

        printf("=======================\n");
        printf("Result of Question B: %d\n", res_b);

        for(int i = 0; i < size; i++) {
            MPI_Send(&res_b, 1, MPI_INT, i, tag3, MPI_COMM_WORLD); // sending the final result to all processes
        }
    }

    MPI_Recv(&res_b, 1, MPI_INT, 0, tag3, MPI_COMM_WORLD, &status); // all processes receive the final result 

    return res_b;
}

void question_c(int matrix[],int amount,int prev,int next,int rank,int size,MPI_Status status,float res_a){

    float res_c = 0;
    float tmp_res = 0;
    int tag4 = 40;
    
    for(prev; prev <= next; prev++){
        tmp_res = tmp_res + (matrix[prev] - res_a) * (matrix[prev] - res_a); // calculating the var of each sub-array
    }

    MPI_Send(&tmp_res, 1, MPI_FLOAT, 0, tag4, MPI_COMM_WORLD); // sending the var of each sub-array

    if(rank == 0) {
        float tmp_result;

        for(int i = 0; i < size; i++) {
            MPI_Recv(&tmp_result, 1, MPI_FLOAT, i, tag4, MPI_COMM_WORLD, &status); // receiving the var of each sub-array
            res_c = res_c + tmp_result; // overal var after the sum of each sub-array's var
        }

        res_c = res_c / amount; // final result
        printf("=======================\n");
        printf("Result of Question C: %f \n", res_c);
    }
}

void question_d(int matrix[],int amount,int prev,int next,int rank,int size,MPI_Status status,int res_b){

    int k = prev;
    int tmp_matrix[next + 1];
    int tag5 = 50;

    for(k; k <= next; k++){
        tmp_matrix[k] = abs(matrix[k] - res_b) * abs(matrix[k] - res_b); // calculating the given formula of each sub-array
    }

    MPI_Send(&prev, 1, MPI_INT, 0, tag5, MPI_COMM_WORLD); // sending the bottom limit of sub-array
    MPI_Send(&next, 1, MPI_INT, 0, tag5, MPI_COMM_WORLD); // sending the top limit of sub-array
    MPI_Send(&tmp_matrix, next + 1, MPI_INT, 0, tag5, MPI_COMM_WORLD); // sending the whole sub-array

    if(rank == 0) {
        int res_d[amount];
        int tmp_result;

        for(int i = 0; i < size; i++) {
            MPI_Recv(&prev, 1, MPI_INT, i, tag5, MPI_COMM_WORLD, &status); // recieving the bottom limit of sub-array
            MPI_Recv(&next, 1, MPI_INT, i, tag5, MPI_COMM_WORLD, &status); // recieving the top limit of sub-array
            MPI_Recv(&tmp_matrix, next + 1, MPI_INT, i, tag5, MPI_COMM_WORLD, &status); // recieving the whole sub-array

            for(int j = prev; j < next + 1; j++){
                res_d[j] = tmp_matrix[j]; // final result = merging of each sub-array 
            }
        }

        printf("=======================\n");
        printf("Results of Question D: \n");

        for(int i = 0; i < amount; i++){
            printf("%d\n",res_d[i]);
        }
    }
}

int main (int argc, char **argv){

    int rank,size,amount,num;
    int i,j,prev,next;
    int tag1 = 10;
    float res_a;
    int res_b;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Status status;
    
    if(size <= 1) {
        printf("ERROR: You need more processors.");
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    while(1){
    
        if(rank == 0) {
            printf("Give amount of numbers: ");
            scanf("%d", &amount);
        }

        if(rank == 0) {
            int tmp_matrix[amount];
            printf("Give %d numbers: \n", amount);
            num = amount/size; //num = the amount of sub-arrays we are going to have
            for(i = 0; i < amount; i++) {
                scanf("%d",&tmp_matrix[i]);
            }

            for(j = 0; j < size; j++) {
                prev = j * num; //the bottom limit (first place of an element) of the sub-array
                next = prev + (num - 1); // the top limit (last place of an element) of the sub-array
                MPI_Send(&amount, 1, MPI_INT, j, tag1, MPI_COMM_WORLD); // sending the amount of numbers that user gave us
                MPI_Send(&tmp_matrix, amount, MPI_INT, j, tag1, MPI_COMM_WORLD); // sending the numbers that user gave us
                MPI_Send(&prev, 1, MPI_INT, j, tag1, MPI_COMM_WORLD); // sending the bottom limit
                MPI_Send(&next, 1, MPI_INT, j, tag1, MPI_COMM_WORLD); // sending the top limit
            }
        } 

        int matrix[amount];
        MPI_Recv(&amount, 1, MPI_INT, 0, tag1, MPI_COMM_WORLD, &status); // recieve the amount of numbers that user gave us
        MPI_Recv(&matrix, amount, MPI_INT, 0, tag1, MPI_COMM_WORLD, &status); // recieve the numbers that user gave us
        MPI_Recv(&prev, 1, MPI_INT, 0, tag1, MPI_COMM_WORLD, &status); // recieve the bottom limit
        MPI_Recv(&next, 1, MPI_INT, 0, tag1, MPI_COMM_WORLD, &status); // recieve the top limit 

        res_a = question_a(matrix,amount,prev,next,rank,size,status); // calling question_a function
        res_b = question_b(matrix,amount,prev,next,rank,size,status); // calling question_b function
        question_c(matrix,amount,prev,next,rank,size,status,res_a); // calling question_c function
        question_d(matrix,amount,prev,next,rank,size,status,res_b); // calling question_d function

        if(rank == 0 ){
            int answer;
            
            //menu more details on pdf file
            printf("===== CHOICE MENU =====\n");
            printf(" Press 1 to Continue\n");
            printf(" Press 2 to Exit\n");
            printf("=======================\n");
            printf("Choice: ");
            scanf("%d",&answer);

            if(answer == 1){
                i = 0;
                j = 0;
                prev = 0;
                next = 0;
            } else {
                return 0;
            }

            while(answer != 1 && answer != 2){
                printf("ERROR: Invalid Menu Input!!!\n");
                printf("Try Again!!!\n");
                printf("=======================\n\n");
                printf("===== CHOICE MENU =====\n");
                printf(" Press 1 to Continue\n");
                printf(" Press 2 to Exit\n");
                printf("=======================\n");
                printf("Choice: ");
                scanf("%d",&answer);
            }        
        }
    }

    MPI_Finalize();
}