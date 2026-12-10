
#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"
// creating the empty matrix
Matrix matrix_create(int rows, int cols)
{
    Matrix matrix;

    matrix.rows = 0;
    matrix.cols = 0;
    matrix.data = NULL;

    if (rows <= 0 || cols <= 0) {
        return matrix;
    }

    matrix.data = malloc((size_t)rows * (size_t)cols * sizeof(float));

    if (matrix.data == NULL) {
        return matrix;
    }

    matrix.rows = rows;
    matrix.cols = cols;

    return matrix;
}

//Setting the values for the empty matrix 

void matrix_set_values(Matrix *matrix)
{
    if (matrix == NULL || matrix->data == NULL) {
        return;
    }

    int size = matrix->rows * matrix->cols;

    for (int i = 0; i < size; i++)
    {
        matrix->data[i] = (float)(i + 1);
    }
}

//Implementing the matrix print


void matrix_print(Matrix *matrix)
{
    if (matrix == NULL || matrix->data == NULL) {
        return;
    }

    for (int i = 0; i < matrix->rows; i++)
    {
        for (int j = 0; j < matrix->cols; j++)
        {
            printf("%.2f ", matrix->data[i * matrix->cols + j]);
        }

        printf("\n");
    }
}


// freeing the allocated memory for the matrix values 
void matrix_free(Matrix *matrix)
{
    if (matrix == NULL) 
    {
        return;
    }

    free(matrix->data);

    matrix->data = NULL;
    matrix->rows = 0;
    matrix->cols = 0;
}


// PERFORMING MATRIX OPERATIONS 
// Addation of matrices
Matrix matrix_add(Matrix *a, Matrix *b)
{
    Matrix result = {0, 0, NULL};

    // Check for NULL pointers and invalid matrices
    if (a == NULL || b == NULL ||
        a->data == NULL || b->data == NULL) {
        return result;
    }

    // Dimensions must match
    if (a->rows != b->rows || a->cols != b->cols) {
        printf("Error: Matrix dimensions do not match.\n");
        return result;
    }

    // Create result matrix
    result = matrix_create(a->rows, a->cols);

    if (result.data == NULL) {
        return result;
    }

    int size = a->rows * a->cols;

    // Add corresponding elements
    for (int i = 0; i < size; i++)
    {
        result.data[i] = a->data[i] + b->data[i];
    }

    return result;
}

// Transpose of a matrix

Matrix matrix_transpose(Matrix *matrix)
{
    Matrix result = {0, 0, NULL};

    if (matrix == NULL || matrix->data == NULL) {
        return result;
    }

    // Create a matrix with swapped dimensions.
    result = matrix_create(matrix->cols, matrix->rows);

    if (result.data == NULL) {
        return result;
    }

    for (int i = 0; i < matrix->rows; i++) {
        for (int j = 0; j < matrix->cols; j++) {

            result.data[j * result.cols + i] =
                matrix->data[i * matrix->cols + j];

        }
    }

    return result;
}


//Multiplication of matrix


Matrix matrix_multiply(Matrix *a, Matrix *b)
{
    Matrix result = {0, 0, NULL};

    if (a == NULL || b == NULL ||
        a->data == NULL || b->data == NULL) {
        return result;
    }

    // Check whether multiplication is possible.
    if (a->cols != b->rows) {
        printf("Error: Invalid matrix dimensions.\n");
        return result;
    }

    // Result dimensions: A.rows x B.cols
    result = matrix_create(a->rows, b->cols);

    if (result.data == NULL) {
        return result;
    }

    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < b->cols; j++) {

            float sum = 0.0f;

            for (int k = 0; k < a->cols; k++) {

                sum += a->data[i * a->cols + k] *
                       b->data[k * b->cols + j];

            }

            result.data[i * result.cols + j] = sum;
        }
    }

    return result;
}

//Matrix-Vector multiplication

void matrix_vector_multiply(Matrix *matrix, const float *vector, float *result)
{
    if (matrix == NULL || matrix->data == NULL ||
        vector == NULL || result == NULL) {
        return;
    }

    for (int i = 0; i < matrix->rows; i++) {

        float sum = 0.0f;

        for (int j = 0; j < matrix->cols; j++) {

            sum += matrix->data[i * matrix->cols + j]
                   * vector[j];

        }

        result[i] = sum;
    }
}
