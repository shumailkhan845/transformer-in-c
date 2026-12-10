
#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "matrix.h"

int main(void)
{

    float x = 0.1f;
    float y = 0.2f;

    float result = x + y;

    printf("\nFloating point result: %.10f\n", result);

    assert(fabsf(result - 0.3f) < 0.0001f);

    printf("Floating point test passed!\n");
}

