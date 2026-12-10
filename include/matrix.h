
#ifndef MATRIX_H
#define MATRIX_H

typedef struct {
    int rows;
    int cols;
    float *data;
} Matrix;


Matrix matrix_create(int rows, int cols);

void matrix_set_values(Matrix *matrix);

void matrix_print(Matrix *matrix);

void matrix_free(Matrix *matrix);

Matrix matrix_add(Matrix *a, Matrix *b);

Matrix matrix_transpose(Matrix *matrix);

Matrix matrix_multiply(Matrix *a, Matrix *b);

void matrix_vector_multiply(Matrix *matrix, const float *vector, float *result);

#endif
