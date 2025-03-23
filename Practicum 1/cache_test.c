#include "message.h"
#include "numtrie.h"
#include "genrand.c"
#include "message_bots.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define CACHE_SIZE 256  // Modify cache size for testing
#define TOTAL_ACCESSES 1000  // Number of random message accesses for testing

// Replacement policy enum
typedef enum {
    FIFO,
    LRU
} replacement_policy_t;

// Current caching policy
typedef struct {
    char identifiers[CACHE_SIZE][11];  // stores message identifiers
    message_t *messages[CACHE_SIZE];  // stores pointers to message objects
    int access_order[CACHE_SIZE];     // tracks LRU order
} cache_t;

cache_t cache;  // Global cache structure
numtrie_t *message_store;  // Trie-based message storage
replacement_policy_t current_policy = LRU;  // Default policy to LRU

// Function prototypes
message_t* create_msg(const char *identifier, time_t time_sent, const char *sender, const char *receiver, const char *message);
void* search(numtrie_t* trie, char* sequence);

// Initialize cache
void init_cache() {
    for (int i = 0; i < CACHE_SIZE; i++) {
        cache.messages[i] = NULL;
        cache.access_order[i] = i;  // Initialize access order
    }
}

// Update the LRU order when accessed
void update_lru(int index) {
    int temp = cache.access_order[index];
    // Shift elements down to fill the gap
    for (int i = index; i > 0; i--) {
        cache.access_order[i] = cache.access_order[i - 1];
    }
    // Move the accessed item to the front
    cache.access_order[0] = temp;
}

// Find the least recently used (LRU) item
int find_lru_index() {
    return cache.access_order[CACHE_SIZE - 1];  // The last item in the order list
}

// Insert a message using FIFO strategy
void insert_fifo(const char *identifier, message_t *message) {
    int replace_index = 0;  // Always replace the oldest (FIFO)
    cache.messages[replace_index] = message;
    strncpy(cache.identifiers[replace_index], identifier, 11);
}

// Insert a message using LRU strategy
void insert_lru(const char *identifier, message_t *message) {
    int replace_index = find_lru_index();  // Find LRU item to replace
    cache.messages[replace_index] = message;
    strncpy(cache.identifiers[replace_index], identifier, 11);
    update_lru(replace_index);
}

// Insert message into the cache using the chosen policy
void insert_into_cache(const char *identifier, message_t *message) {
    if (current_policy == FIFO) {
        insert_fifo(identifier, message);
    } else if (current_policy == LRU) {
        insert_lru(identifier, message);
    }
}

// Check if a message exists in the cache
message_t *check_cache(const char *identifier) {
    for (int i = 0; i < CACHE_SIZE; i++) {
        if (cache.messages[i] != NULL && strcmp(cache.identifiers[i], identifier) == 0) {
            if (current_policy == LRU) {
                update_lru(i);  // Update access order for LRU
            }
            return cache.messages[i];  // Cache hit
        }
    }
    return NULL;  // Cache miss
}

// Simulate cache behavior and measure performance
void simulate_cache_behavior() {
    int hits = 0, misses = 0;
    srand(time(NULL));

    for (int i = 0; i < TOTAL_ACCESSES; i++) {
        char random_id[11];
        int message_id = weighted_random_message();
        snprintf(random_id, sizeof(random_id), "%010d", message_id);

        message_t *message = check_cache(random_id);
        if (message) {
            hits++;
        } else {
            misses++;
            message = (message_t *)search(message_store, random_id);
            if (message) {
                insert_into_cache(random_id, message);
            }
        }
    }

    printf("Cache Hits: %d\n", hits);
    printf("Cache Misses: %d\n", misses);
    printf("Cache Hit Ratio: %.2f%%\n", (hits / (float)TOTAL_ACCESSES) * 100);
}

// Main function to initialize and run the simulation
int main(int argc, char *argv[]) {
    // Set caching policy based on command-line argument
    if (argc > 1 && strcmp(argv[1], "fifo") == 0) {
        current_policy = FIFO;
        printf("Using FIFO caching strategy\n");
    } else {
        current_policy = LRU;
        printf("Using LRU caching strategy (default)\n");
    }

    message_store = init_numtrie();
    init_cache();

    // Add 50 test messages to the trie
    for (int i = 0; i < 50; i++) {
        char id[11];
        snprintf(id, sizeof(id), "%010d", i);
        message_t *msg = create_msg(id, time(NULL), "sender", "receiver", "test message");
        add_node(message_store, msg, id);
    }

    simulate_cache_behavior();
    free_trie(message_store);
    return 0;
}
