/* 
Uses functions written in functions.c to perform various math operations on 2 matrices with randomly generated values 
from -10.0 to 10.0. 
Written by: Oriana Rueckert
Date: March 23, 2024        
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "functions.h" 
#include "functions.c" 

/*
This function takes in command line arguments in terminal that correspond with the dimensions of 2 matrices that will have
randomly generated values for elements along with the operation looking to be performed. Based on the input, it will call 
the correct functions written in functions.c. 

Input:
    int argc: integer representing the number of command line arguments passed to the program
    int *argv[]: is an array of strings that holds the actual command line input arguments
        If inputted correctly, the input should be as follows:
        argv[0]: name of the program
        argv[1]: integer N1 corresponding to the number of rows of matrix A
        argv[2]: integer M1 corresponding to the number of columns of matrix A
        argv[3]: integer N2 corresponding to the number of rows of matrix B
        argv[4]: integer M2 corresponding to the number of columns of matrix B
        argv[5]: char[] that will be "add", "subtract", "multiply" or "solve"
        argv[6]: char[] that can have "print", does not have to be included as an argument

Output:
    The function will return an integer if nothing else in the program has been returned

*/
int main(int argc, char *argv[]){ 
    srand(time(NULL));

    // Check if the number of arguments is correct, if not print to the user what should've been inputted 
    if (argc < 6 || argc > 7){
        printf("Usage: %s nrows_A ncols_A nrows_B ncols_B <operation> [print]\n", argv[0]);
        return 1;
    }

    // Retrieves the input arguments and converts to corresponding data types
    int N1 = atoi(argv[1]);
    int M1 = atoi(argv[2]);
    int N2 = atoi(argv[3]);
    int M2 = atoi(argv[4]);
    char *operation = argv[5];

    int print = 0;
    if (argc == 7){
        char *possiblePrint = argv[6];
        if(strcmp(possiblePrint,"print") == 0){ 
            print = 1;
        }
    }
    
    // Generates random matrices A and B
    double A[N1][M1];
    double B[N2][M2];
    generateMatrix(N1, M1, A);
    generateMatrix(N2, M2, B);


    // Compares and determines which operation to perform based on argument entered by user
    double result[N1][M2];
    if(strcmp(operation, "add") == 0){
        addMatrices(N1, M1, A, N2, M2, B, result);
    }else if(strcmp (operation, "subtract") == 0){
        subtractMatrices(N1, M1, A, N2, M2, B, result);
    }else if(strcmp (operation, "multiply") == 0){
        multiplyMatrices(N1, M1, A, N2, M2, B, result);
    }else if(strcmp (operation, "solve") == 0){
        solveLinearSystem(N1, M1, A, N2, M2, B, result);
    }else{
        printf("Invalid operation entered as input. Allowed operations: 'add', 'subtract', 'multiply' or 'solve'. \n");
    }
    
    if (print){
        printf("Matrix A:\n");
        printMatrix(N1, M1, A);

        printf("Matrix B:\n");
        printMatrix(N2, M2, B); 

        printf("Result: \n");
        printMatrix(N1, M2, result);
    }

    return 0;
}
