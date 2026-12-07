
#include <stdio.h>
#include <assert.h>
#include "matrix.h"

int main(void)
{
    Matrix a = matrix_create(2, 3);
    Matrix b = matrix_create(3, 2);

    if (a.data == NULL || b.data == NULL) {
        printf("Matrix allocation failed.\n");
        matrix_free(&a);
        matrix_free(&b);
        return 1;
    }

    float values_a[] = {1, 2, 3, 4, 5, 6};
    float values_b[] = {7, 8, 9, 10, 11, 12};

    for (int i = 0; i < 6; i++) {
        a.data[i] = values_a[i];
        b.data[i] = values_b[i];
    }

    printf("Matrix A:\n");
    matrix_print(&a);

    printf("\nMatrix B:\n");
    matrix_print(&b);

    Matrix c = matrix_multiply(&a, &b);

    if (c.data == NULL) {
        printf("Multiplication failed.\n");
        matrix_free(&a);
        matrix_free(&b);
        return 1;
    }

    printf("\nMultiplication Result:\n");
    matrix_print(&c);

    assert(c.rows == 2);
    assert(c.cols == 2);

    assert(c.data[0] == 58);
    assert(c.data[1] == 64);
    assert(c.data[2] == 139);
    assert(c.data[3] == 154);

    printf("\nMultiplication test passed!\n");

    matrix_free(&a);
    matrix_free(&b);
    matrix_free(&c);

    return 0;
}
