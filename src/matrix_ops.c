#include "matrix_ops.h"
#include <stdlib.h>
#include <time.h>

/**
 * Allocate matrix memory in a single contiguous block for better spatial locality.
 */
matrix_t* matrix_create(int rows, int cols) {
    matrix_t *m = (matrix_t*)malloc(sizeof(matrix_t));
    m->rows = rows;
    m->cols = cols;
    m->data = (double*)malloc(rows * cols * sizeof(double));
    return m;
}

void matrix_free(matrix_t *m) {
    if (m) {
        free(m->data);
        free(m);
    }
}

/**
 * Fill matrix with random doubles to avoid compiler optimizations on zero-filled memory.
 */
void matrix_init_rand(matrix_t *m) {
    for (int i = 0; i < m->rows * m->cols; i++) {
        m->data[i] = (double)rand() / RAND_MAX;
    }
}

/**
 * Standard i-j-k multiplication.
 * Note the inner loop: access to B[k][j] causes heavy cache misses 
 * as it jumps across rows (stride-access).
 */
void multiply_naive(const matrix_t *A, const matrix_t *B, matrix_t *C, cache_sim_t *sim) {
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < B->cols; j++) {
            double sum = 0;
            for (int k = 0; k < A->cols; k++) {
                // Audit memory accesses for A[i][k] and B[k][j]
                cache_access(sim, &A->data[i * A->cols + k]);
                cache_access(sim, &B->data[k * B->cols + j]);
                
                sum += A->data[i * A->cols + k] * B->data[k * B->cols + j];
            }
            C->data[i * C->cols + j] = sum;
            cache_access(sim, &C->data[i * C->cols + j]);
        }
    }
}

/**
 * Tiled (Blocked) multiplication.
 * Breaks the problem into sub-matrices (tiles) that fit entirely within the cache.
 * Dramatically increases temporal locality.
 */
void multiply_tiled(const matrix_t *A, const matrix_t *B, matrix_t *C, int tile_size, cache_sim_t *sim) {
    for (int ih = 0; ih < A->rows; ih += tile_size) {
        for (int jh = 0; jh < B->cols; jh += tile_size) {
            for (int kh = 0; kh < A->cols; kh += tile_size) {
                
                // Process the sub-block (tile)
                for (int i = ih; i < ih + tile_size && i < A->rows; i++) {
                    for (int j = jh; j < jh + tile_size && j < B->cols; j++) {
                        double sum = (kh == 0) ? 0 : C->data[i * C->cols + j];
                        for (int k = kh; k < kh + tile_size && k < A->cols; k++) {
                            
                            cache_access(sim, &A->data[i * A->cols + k]);
                            cache_access(sim, &B->data[k * B->cols + j]);
                            
                            sum += A->data[i * A->cols + k] * B->data[k * B->cols + j];
                        }
                        C->data[i * C->cols + j] = sum;
                        cache_access(sim, &C->data[i * C->cols + j]);
                    }
                }

            }
        }
    }
}