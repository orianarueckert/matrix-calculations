/* 
This file contains 8 functions to perform various operations of matrices, along with generating a matrix with random numbers and printing a matrix.
This file is used in math_matrix.c
Written by: Oriana Rueckert
Date: March 23, 2024      
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "functions.h"

// declaration of functions not in functions.h
void swapRow(int rows, int cols, double matrix[rows][cols], int i, int j);
void backSub(int rows, int cols, double mat[rows][cols], int N1, int M2, double x[N1][M2]);

/* 
This function generates a random matrix with double precision values from -10.0 to 10.0 of size rows by cols.  

Input:
    int rows: an integer corresponding to the number of rows of the matrix
    int cols: an integer corresponding to the number of cols of the matrix
    double matrix[rows][cols]: a 2D matrix rows by cols containing double precision numbers

Output:
    There is no return value, but the elements of matrix[][] will be assigned random doubles from -10.0 to 10.0
*/
void generateMatrix(int rows, int cols, double matrix[rows][cols]) {
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            matrix[i][j] = (-10.0 + ((double)rand() / RAND_MAX) * 20.0); //generates random numbers between -10.0 to 10.0
        }
    }

}

/*
This funcion prints any matrix in a user-friendly way. 

Input:
    int rows: an integer corresponding to the number of rows of the matrix
    int cols: an integer corresponding to the number of cols of the matrix
    double matrix[rows][cols]: a 2D array containing double precision numbers with dimensions rows by cols

Output: 
    There is no return value, the function only prints to the terminal. 

*/
void printMatrix(int rows, int cols, double matrix[rows][cols]) {
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            printf("%lf\t", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

/*
This funcion adds 2 matrices element by element. If the dimensions of the matrices are not compatible for addition, the function will print an error message. 

Input:
    int N1: integer corresponding to number of rows of matrix A
    int M1: integer corresponding to number of columns of matrix A
    double A[N1][M1]: a 2D array containing double precision numbers with dimensions N1 by M1
    int N2: integer corresponding to number of rows of matrix B
    int M2: integer corresponding to number of columns of matrix B
    double B[N1][M1]: a 2D array containing double precision numbers with dimensions N2 by M2
    double result[N1][M2]: a 2D array containing double precision numbers with dimensions N1 by M2, representing result of adding A and B

Output: 
    There is no return value, the function adds corresponding elements of A and B, assigning them to result if the dimensions are compatible. 
    For the dimensions to be compatible, the number of rows of A must equal the number of rows of B and number of columns of A must equal number of columns of B. 

*/
void addMatrices(int N1, int M1, double A[N1][M1], int N2, int M2, double B[N2][M2], double result[N1][M2]) {
    if(N1 != N2 || M1 != M2){
        printf("The dimensions of A and B are incompatible for addition. \n");
        return;
    }
    for(int i = 0; i < N1; i++){
        for(int j = 0; j < M2; j++){
            result[i][j] = A[i][j] + B[i][j];
        }
    }
    
}

/*
This funcion subtracts 2 matrices element by element. If the dimensions of the matrices are not compatible for subtraction, the function will print an error message. 

Input:
    int N1: integer corresponding to number of rows of matrix A
    int M1: integer corresponding to number of columns of matrix A
    double A[N1][M1]: a 2D array containing double precision numbers with dimensions N1 by M1
    int N2: integer corresponding to number of rows of matrix B
    int M2: integer corresponding to number of columns of matrix B
    double B[N1][M1]: a 2D array containing double precision numbers with dimensions N2 by M2
    double result[N1][M2]: a 2D array containing double precision numbers with dimentions N1 by M2, representing result of subtracting A and B

Output: 
    There is no return value, the function subtracts corresponding elements of A and B, assigning them to result if the dimensions are compatible. 
    For the dimensions to be compatible, the number of rows of A must equal the number of rows of B and number of columns of A must equal number of columns of B. 

*/
void subtractMatrices(int N1, int M1, double A[N1][M1], int N2, int M2, double B[N2][M2], double result[N1][M2]) {
    if(N1 != N2 || M1 != M2){
        printf("The dimensions of A and B are incompatible for subtraction. \n");
        return;
    }
    for(int i = 0; i < N1; i++){
        for(int j = 0; j < M2; j++){
            result[i][j] = A[i][j] - B[i][j];
        }
    }
    
}

/* 
This funcion multiplies 2 matrices. If the dimensions of the matrices are not compatible for multipication, the function will print an error message. 

Input:
    int N1: integer corresponding to number of rows of matrix A
    int M1: integer corresponding to number of columns of matrix A
    double A[N1][M1]: a 2D array containing double precision numbers with dimensions N1 by M1
    int N2: integer corresponding to number of rows of matrix B
    int M2: integer corresponding to number of columns of matrix B
    double B[N1][M1]: a 2D array containing double precision numbers with dimensions N2 by M2
    double result[N1][M2]: a 2D array containing double precision numbers with dimentions N1 by M2, representing result of multiplying A and B

Output: 
    There is no return value, the function multiplies A by B if the dimensions are compatible and assigns the answer to result[][].
    For the dimensions to be compatible, the number of columns of A must equal the number of rows of B. 
    To multiply A by B, the result matrix is found by the dot product of the current row of A and column of B.

*/
void multiplyMatrices(int N1, int M1, double A[N1][M1], int N2, int M2, double B[N2][M2], double result[N1][M2]) {
    if(M1 != N2){
        printf("The dimensions of A and B are incompatible for multipication. \n");
        return;
    }
    for(int i = 0; i < N1; i++){
        for(int j = 0; j < M2; j++){
            result[i][j] = 0;
            for(int k = 0; k < M1; k++){
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    
}

/* 
This function solves the linear system of equations Ax = B for x using Gaussian elimination with back substitution. If the dimensions of the matrices are not compatible, the function will print an error message.
I used the following resources to help write this function: https://www.youtube.com/watch?v=GKkUU4T6o08, https://www.geeksforgeeks.org/gaussian-elimination/ 
For the dimensions to be compatible, the nunber of rows of A must be equal to the number of rows of B. If this condition is satisfied, function combines A and B into an augmented matrix. 
Then, by forward elimination, the augmented matrix gets row reduced by many for loops and calling helper function swapRow(). 
Once the for loop has executed, backSub() is called to then use the back substitution method to find the answer to the system of linear equations. 

Input:
    int N1: integer corresponding to number of rows of matrix A
    int M1: integer corresponding to number of columns of matrix A
    double A[N1][M1]: a 2D array containing double precision numbers with dimensions N1 by M1
    int N2: integer corresponding to number of rows of matrix B
    int M2: integer corresponding to number of columns of matrix B
    double B[N1][M1]: a 2D array containing double precision numbers with dimensions N2 by M2
    double x[N1][M2]: a 2D array containing double precision numbers with dimensions N1 by M2, representing result of the x vector in Ax=B

Output: 
    There is no return value, the function finds x if Ax = B has compatible dimensions. 


*/
void solveLinearSystem (int N1, int M1, double A[N1][M1], int N2, int M2, double B[N2][M2], double x[N1][M2]){
    if(N1 != N2){
        printf("The dimensions of A and B are incompatible, cannot be calculated.\n");
        return;
    }

    double augMatrix[N1][M1+1]; // initialize double precision matrix that will be the augmented matrix of [A B]

    // Starting with the element 0,0 of augMatrix, the elements of augMatrix is assigned to the elements of A, except for the last column will be assigned to the elements of B
    for(int i = 0; i < N1; i++){
        for(int j = 0; j < M1 + 1; j++){
            if(j == M1){ 
                augMatrix[i][j] = B[i][0];
            }else{
                augMatrix[i][j] = A[i][j];
            }
        }
    }

    
    // This for loop row reduces the augmented matrix created above using forward elimination
    for(int k = 0; k < N1; k++){
        // initialize index for pivot and maximum value
        int iMax = k;
        int vMax = augMatrix[iMax][k];

        // find possible greatest absolute value in the current column to be used as the pivot row
        for(int i = k + 1; i < N1; i++){ 
            if(fabs(augMatrix[i][k]) > vMax){
                vMax = augMatrix[i][k];
                iMax = i;
            }
        }

        // swap greatest value row with the current if the current row isn't already largest, do this by calling helper function
        if(iMax != k){
            swapRow(N1, M1+1, augMatrix, k, iMax);
        }

        for(int i = k + 1; i < N1; i++){
            // that will set the current row kth element to 0, therefore remaining kth column to 0
            double factor = augMatrix[i][k]/augMatrix[k][k]; 

            // subtract current mutltiple of corresponding kth row element
            for(int j = k + 1; j <= N1; j++){
                augMatrix[i][j] -= augMatrix[k][j]*factor;
            }

            // filling lover triangular matrix with zeros
            augMatrix[i][k] = 0;  
        }

    } 

    backSub(N1, M1+1, augMatrix, N1, M2, x);

}


/*
Function that performs the elementary row operation of swapping 2 rows. 

Input:
    int rows: integer corresponding to number of rows of matrix
    int cols: integer corresponding to number of columns of matrix
    double matrix[N1][M1]: a 2D array containing double precision numbers with dimensions rows by cols
    int i: integer representing row to be swapped
    int j: integer representing other row to be swapped

Output:
    There is no output to this function. The function swaps elements of one row with other row and assigns them to matrix. 
*/
void swapRow(int rows, int cols, double matrix[rows][cols], int i, int j){
    for(int k = 0; k <= rows; k++){
        double temp = matrix[i][k];
        matrix[i][k] = matrix[j][k];
        matrix[j][k] = temp;
    }
}

/*
Function to calculate the values of x in the equation Ax = B from the row echelon form of the augmented matrix [A B]. Begins with the last equation to solve for the last unknown in x and works
backwards, ending with the first element of x. As it is moving up the equation, it substitutes the values already found to find next value. 

Input:
    int rows: integer corresponding to number of rows of matrix
    int cols: integer corresponding to number of columns of matrix
    double matrix[N1][M1]: a 2D array containing double precision numbers with dimensions rows by cols, represents augmented matrix of inputed matrices
    int N1: integer corresponding to number of rows of x
    int M2: integer corresponding to number of columns of x
    double x[N1][M2]: a 2D array containing double precision numbers with dimensions N1 by M2

Output:
    The function does not return anything. It assigns the correct values to x that satisfies the equation Ax = B
*/
void backSub(int rows, int cols, double matrix[rows][cols], int N1, int M2, double x[N1][M2]){
    // start with the last value of vector x
    for (int i = rows-1; i >= 0; i--){
        
        // start with RHS of the equation
        x[i][0] = matrix[i][rows];
 
        // for loop starts at i+1 since matrix is upper triangular (entries below main diagonal are 0)
        for (int j=i+1; j<rows; j++){
            // subtract all the LHS values except the coefficient of the variable whose value is being calculated
            x[i][0] -= matrix[i][j] * x[j][0];
        }
 
        // divide the RHS by the coefficient of the element of x being calculated
        x[i][0] = x[i][0]/matrix[i][i];
    }
 
}