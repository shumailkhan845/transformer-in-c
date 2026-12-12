
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "tensor.h"

Tensor tensor_create(size_t ndim, const size_t* shape)
{
    Tensor tensor = { 0 };

    if (shape == NULL || ndim == 0 ||
        ndim > TENSOR_MAX_DIMS) {
        return tensor;
    }

    size_t total = 1;

    for (size_t i = 0; i < ndim; i++) {

        if (shape[i] == 0 || total > SIZE_MAX / shape[i]) {
            return tensor;
        }

        total *= shape[i];
    }

    if (total > SIZE_MAX / sizeof(float)) {
        return tensor;
    }

    tensor.data = malloc(total * sizeof(float));

    if (tensor.data == NULL) {
        return tensor;
    }

    tensor.ndim = ndim;
    tensor.size = total;

    for (size_t i = 0; i < ndim; i++) {
        tensor.shape[i] = shape[i];
    }

    return tensor;
}


size_t tensor_get_index(const Tensor* tensor, const size_t* indices)
{
    if (tensor == NULL || tensor->data == NULL ||
        indices == NULL || tensor->ndim == 0) {
        return SIZE_MAX;
    }

    size_t index = 0;
    size_t stride = 1;

    // Traverse dimensions from last to first.
    for (size_t i = tensor->ndim; i-- > 0;) {

        // Check whether coordinate is valid.
        if (indices[i] >= tensor->shape[i]) {
            return SIZE_MAX;
        }

        index += indices[i] * stride;

        stride *= tensor->shape[i];
    }

    return index;
}

int tensor_set(Tensor* tensor, const size_t* indices, float value)
{
    size_t index = tensor_get_index(tensor, indices);

    if (index == SIZE_MAX) {
        return 0;
    }

    tensor->data[index] = value;

    return 1;
}


int tensor_get(const Tensor* tensor, const size_t* indices, float* value)
{
    if (value == NULL) {
        return 0;
    }

    size_t index = tensor_get_index(tensor, indices);

    if (index == SIZE_MAX) {
        return 0;
    }

    *value = tensor->data[index];

    return 1;
}


void tensor_free(Tensor* tensor)
{
    if (tensor == NULL) {
        return;
    }

    free(tensor->data);

    tensor->data = NULL;
    tensor->ndim = 0;
    tensor->size = 0;

    for (size_t i = 0; i < TENSOR_MAX_DIMS; i++) {
        tensor->shape[i] = 0;
    }
}
