/*
 * Matrix Addition and Multiplication using Two-Dimensional Arrays
 * 26GE005 Problem Solving Using C - Mini Project
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int  readInt(void);
void readMatrix(int m[MAX][MAX], int *rows, int *cols, char name);
void printMatrix(int m[MAX][MAX], int rows, int cols);
void addMatrices(int a[MAX][MAX], int b[MAX][MAX], int s[MAX][MAX],
                 int rows, int cols);
void multiplyMatrices(int a[MAX][MAX], int b[MAX][MAX], int p[MAX][MAX],
                      int r1, int c1, int c2);

/* Reads one integer and stops the program on non-numeric input */
int readInt(void)
{
    int x;
    if (scanf("%d", &x) != 1) {
        printf("\nError: please enter numbers only.\n");
        exit(1);
    }
    return x;
}

void readMatrix(int m[MAX][MAX], int *rows, int *cols, char name)
{
    do {
        printf("\nRows and columns of matrix %c (1-%d): ", name, MAX);
        *rows = readInt();
        *cols = readInt();
        if (*rows < 1 || *rows > MAX || *cols < 1 || *cols > MAX)
            printf("Error: size must be between 1 and %d.\n", MAX);
    } while (*rows < 1 || *rows > MAX || *cols < 1 || *cols > MAX);

    for (int i = 0; i < *rows; i++) {
        for (int j = 0; j < *cols; j++) {
            printf("%c[%d][%d]: ", name, i + 1, j + 1);
            m[i][j] = readInt();
        }
    }
}

void printMatrix(int m[MAX][MAX], int rows, int cols)
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            printf("%6d", m[i][j]);
        printf("\n");
    }
}

void addMatrices(int a[MAX][MAX], int b[MAX][MAX], int s[MAX][MAX],
                 int rows, int cols)
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            s[i][j] = a[i][j] + b[i][j];
}

void multiplyMatrices(int a[MAX][MAX], int b[MAX][MAX], int p[MAX][MAX],
                      int r1, int c1, int c2)
{
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            p[i][j] = 0;
            for (int k = 0; k < c1; k++)
                p[i][j] += a[i][k] * b[k][j];
        }
    }
}

int main(void)
{
    int a[MAX][MAX], b[MAX][MAX], result[MAX][MAX];
    int r1 = 0, c1 = 0, r2 = 0, c2 = 0;
    int choice;

    do {
        printf("\n===== MATRIX OPERATIONS =====\n");
        printf("1. Enter matrices\n");
        printf("2. Display matrices\n");
        printf("3. Add matrices\n");
        printf("4. Multiply matrices\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        choice = readInt();

        if (choice >= 2 && choice <= 4 && r1 == 0) {
            printf("Please enter the matrices first (choice 1).\n");
            continue;
        }

        switch (choice) {
        case 1:
            readMatrix(a, &r1, &c1, 'A');
            readMatrix(b, &r2, &c2, 'B');
            break;
        case 2:
            printf("\nMatrix A:\n");
            printMatrix(a, r1, c1);
            printf("\nMatrix B:\n");
            printMatrix(b, r2, c2);
            break;
        case 3:
            if (r1 != r2 || c1 != c2) {
                printf("Addition not possible: sizes must be equal.\n");
            } else {
                addMatrices(a, b, result, r1, c1);
                printf("\nSum of A and B:\n");
                printMatrix(result, r1, c1);
            }
            break;
        case 4:
            if (c1 != r2) {
                printf("Multiplication not possible: columns of A must equal rows of B.\n");
            } else {
                multiplyMatrices(a, b, result, r1, c1, c2);
                printf("\nProduct of A and B:\n");
                printMatrix(result, r1, c2);
            }
            break;
        case 5:
            printf("Thank you.\n");
            break;
        default:
            printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);

    return 0;
}
