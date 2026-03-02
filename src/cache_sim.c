#include "cache_sim.h"
#include <stdlib.h>
#include <math.h>

/**
 * Initialize cache structure and allocate memory for sets and lines.
 * Geometry is calculated based on total size and associativity.
 */
cache_sim_t* cache_init(uint32_t total_size, uint32_t associativity, uint32_t line_size) {
    cache_sim_t *sim = (cache_sim_t*)malloc(sizeof(cache_sim_t));
    if (!sim) return NULL;

    sim->associativity = associativity;
    sim->line_size = line_size;
    sim->num_sets = total_size / (line_size * associativity);
    
    sim->sets = (cache_set_t*)malloc(sizeof(cache_set_t) * sim->num_sets);
    for (uint32_t i = 0; i < sim->num_sets; i++) {
        sim->sets[i].lines = (cache_line_t*)calloc(associativity, sizeof(cache_line_t));
    }

    sim->hits = 0;
    sim->misses = 0;
    sim->clock = 0;

    return sim;
}

/**
 * Main audit logic. Computes tag and index to determine hit/miss status.
 * Implements LRU eviction on misses.
 */
void cache_access(cache_sim_t *sim, void *addr) {
    uintptr_t address = (uintptr_t)addr;
    sim->clock++;

    // Calculate index and tag based on line size and number of sets
    // Offset bits are ignored as we only care about block-level hits
    uint32_t set_index = (address / sim->line_size) % sim->num_sets;
    uintptr_t tag = address / (sim->line_size * sim->num_sets);

    cache_set_t *set = &sim->sets[set_index];
    uint32_t lru_idx = 0;
    uint32_t min_timestamp = UINT32_MAX;

    // Check all ways within the set
    for (uint32_t i = 0; i < sim->associativity; i++) {
        if (set->lines[i].valid && set->lines[i].tag == tag) {
            // Cache Hit
            sim->hits++;
            set->lines[i].timestamp = sim->clock;
            return;
        }
        
        // Track the least recently used line for potential eviction
        if (set->lines[i].timestamp < min_timestamp) {
            min_timestamp = set->lines[i].timestamp;
            lru_idx = i;
        }
    }

    // Cache Miss
    sim->misses++;
    set->lines[lru_idx].valid = true;
    set->lines[lru_idx].tag = tag;
    set->lines[lru_idx].timestamp = sim->clock;
}

/**
 * Reset performance counters without clearing the cache data.
 */
void cache_reset_stats(cache_sim_t *sim) {
    sim->hits = 0;
    sim->misses = 0;
    sim->clock = 0;
}

/**
 * Free all allocated memory for sets and the controller.
 */
void cache_free(cache_sim_t *sim) {
    if (!sim) return;
    for (uint32_t i = 0; i < sim->num_sets; i++) {
        free(sim->sets[i].lines);
    }
    free(sim->sets);
    free(sim);
}