#ifndef CACHE_SIM_H
#define CACHE_SIM_H

#include <stdint.h>
#include <stdbool.h>

/**
 * cache_line_t: Smallest addressable unit in the cache.
 * valid: High if block contains cached data.
 * tag: Extracted address bits used to identify the memory block.
 * timestamp: Logical clock value for LRU eviction logic.
 */
typedef struct {
    bool valid;
    uintptr_t tag;
    uint32_t timestamp;
} cache_line_t;

/**
 * cache_set_t: Container for N-ways in a set-associative architecture.
 */
typedef struct {
    cache_line_t *lines;
} cache_set_t;

/**
 * cache_sim_t: Main controller for the hardware cache simulation.
 * clock: Global tick counter used to track access recency (LRU).
 */
typedef struct {
    cache_set_t *sets;
    uint32_t num_sets;
    uint32_t associativity; 
    uint32_t line_size;     
    
    // Performance counters
    uint64_t hits;
    uint64_t misses;
    uint32_t clock;         
} cache_sim_t;

/* * Simulation Lifecycle Management
 */

// Memory allocation and set-up based on provided geometry
cache_sim_t* cache_init(uint32_t total_size, uint32_t associativity, uint32_t line_size);

// Virtual memory access audit - updates state and performance metrics
void cache_access(cache_sim_t *sim, void *addr);

// Cleanup and memory release
void cache_free(cache_sim_t *sim);

// Reset hit/miss counters without deallocating the structure
void cache_reset_stats(cache_sim_t *sim);

#endif