
#ifndef TENSOR_H
#define TENSOR_H

#include <stddef.h>

#define TENSOR_MAX_DIMS 4

typedef struct {
    size_t ndim;
    size_t shape[TENSOR_MAX_DIMS];
    size_t size;
    float *data;
} Tensor;

Tensor tensor_create(size_t ndim, const size_t *shape);

size_t tensor_get_index(const Tensor *tensor, const size_t *indices);

int tensor_set(Tensor *tensor,const size_t *indices, float value);

int tensor_get(const Tensor *tensor, const size_t *indices, float *value);

void tensor_free(Tensor *tensor);

#endif
