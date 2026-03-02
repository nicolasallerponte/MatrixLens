#ifndef MATRIX_OPS_H
#define MATRIX_OPS_H

#include "cache_sim.h"

/**
 * matrix_t: Linear memory representation of a 2D array.
 * data: Flattened array of size rows * cols for cache-friendly access.
 */
typedef struct {
    double *data;
    int rows;
    int cols;
} matrix_t;

/* * Lifecycle and Memory Management
 */

// Allocate matrix memory and set dimensions
matrix_t* matrix_create(int rows, int cols);

// Deallocate matrix data and structure
void matrix_free(matrix_t *m);

// Populate matrix with random values for benchmarking
void matrix_init_rand(matrix_t *m);

/* * Computational Kernels
 */

/**
 * multiply_naive: Standard triple-loop multiplication.
 * Poor cache locality due to column-wise access on the second operand.
 */
void multiply_naive(const matrix_t *A, const matrix_t *B, matrix_t *C, cache_sim_t *sim);

/**
 * multiply_tiled: Cache-oblivious multiplication using block partitioning.
 * tile_size: Dimensionality of sub-blocks to be pinned in L1/L2 cache.
 */
void multiply_tiled(const matrix_t *A, const matrix_t *B, matrix_t *C, int tile_size, cache_sim_t *sim);

#endif