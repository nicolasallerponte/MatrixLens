#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "matrix_ops.h"
#include "cache_sim.h"

/**
 * CLI Entry point for MatrixLens.
 * Usage: ./matrix_lens <size> <tile_size> <cache_size_kb> <associativity>
 */
int main(int argc, char *argv[]) {
    if (argc < 5) {
        fprintf(stderr, "Usage: %s <size> <tile_size> <cache_size_kb> <associativity>\n", argv[0]);
        return 1;
    }

    // Parse parameters
    int size = atoi(argv[1]);
    int tile_size = atoi(argv[2]);
    uint32_t cache_size = atoi(argv[3]) * 1024; // KB to Bytes
    uint32_t assoc = atoi(argv[4]);
    uint32_t line_size = 64; // Standard cache line size

    srand(time(NULL));

    // Initialize hardware simulation and matrices
    cache_sim_t *sim = cache_init(cache_size, assoc, line_size);
    matrix_t *A = matrix_create(size, size);
    matrix_t *B = matrix_create(size, size);
    matrix_t *C = matrix_create(size, size);

    matrix_init_rand(A);
    matrix_init_rand(B);

    // Naive
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    multiply_naive(A, B, C, sim);
    clock_gettime(CLOCK_MONOTONIC, &end);
    
    double time_naive = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    uint64_t hits_naive = sim->hits;
    uint64_t misses_naive = sim->misses;

    //  Tiled 
    cache_reset_stats(sim);
    clock_gettime(CLOCK_MONOTONIC, &start);
    multiply_tiled(A, B, C, tile_size, sim);
    clock_gettime(CLOCK_MONOTONIC, &end);

    double time_tiled = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    uint64_t hits_tiled = sim->hits;
    uint64_t misses_tiled = sim->misses;

    // Output JSON for Python Integration
    printf("{\n");
    printf("  \"matrix_size\": %d,\n", size);
    printf("  \"tile_size\": %d,\n", tile_size);
    printf("  \"cache_config\": {\"size_kb\": %d, \"associativity\": %d},\n", atoi(argv[3]), assoc);
    printf("  \"naive\": {\"time\": %.6f, \"hits\": %lu, \"misses\": %lu},\n", time_naive, hits_naive, misses_naive);
    printf("  \"tiled\": {\"time\": %.6f, \"hits\": %lu, \"misses\": %lu}\n", time_tiled, hits_tiled, misses_tiled);
    printf("}\n");

    // Cleanup
    matrix_free(A);
    matrix_free(B);
    matrix_free(C);
    cache_free(sim);

    return 0;
}