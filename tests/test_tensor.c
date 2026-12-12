#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include "tensor.h"

int main(void)
{
    printf("===== DAY 3 TENSOR TESTS =====\n");

    // Test 1: 1D tensor
    size_t shape1[] = {5};
    Tensor t1 = tensor_create(1, shape1);

    size_t pos1[] = {3};
    assert(tensor_set(&t1, pos1, 10.5f));

    float value = 0.0f;
    assert(tensor_get(&t1, pos1, &value));
    assert(value == 10.5f);

    printf("Test 1: 1D tensor passed\n");
    tensor_free(&t1);

    // Test 2: 2D tensor
    size_t shape2[] = {3, 4};
    Tensor t2 = tensor_create(2, shape2);

    size_t pos2[] = {2, 3};
    assert(tensor_set(&t2, pos2, 20.5f));

    assert(tensor_get(&t2, pos2, &value));
    assert(value == 20.5f);

    printf("Test 2: 2D tensor passed\n");
    tensor_free(&t2);

    // Test 3: 3D tensor
    size_t shape3[] = {2, 3, 4};
    Tensor t3 = tensor_create(3, shape3);

    size_t pos3[] = {1, 2, 3};
    assert(tensor_set(&t3, pos3, 30.5f));

    assert(tensor_get(&t3, pos3, &value));
    assert(value == 30.5f);

    printf("Test 3: 3D tensor passed\n");

    // Test 4: Invalid index
    size_t invalid[] = {2, 0, 0};
    assert(!tensor_set(&t3, invalid, 5.0f));

    printf("Test 4: Invalid index passed\n");

    tensor_free(&t3);

    printf("\nAll Day 3 tests passed!\n");

    return 0;
}