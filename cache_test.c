#include "message.h"
#include "numtrie.h"
#include "genrand.h"
#include "message_bots.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define TOTAL_ACCESSES 1000
#define CACHE_SIZE 100

// Replacement policy enum
typedef enum {
    RANDOM,
    LRU
} replacement_policy_t;

// Cache structure using Trie
typedef struct {
    numtrie_t *trie;
    replacement_policy_t current_policy;
} cache_t;

cache_t cache;

// Function prototypes
void init_cache();
message_t *check_cache(const char *identifier);
void insert_into_cache(const char *identifier, message_t *message);
void simulate_cache_behavior();

// Initializes the cache using Trie
void init_cache() {
    cache.trie = init_numtrie();
}

int weighted_random_message() {
    int chance = rand() % 100;

    if (chance < 50) {  // 50% chance to access a long-term message
        return generate_short_term_message();
    } else if (chance < 80) {  // Next 30% chance to access a medium-term message
        return generate_medium_term_message();
    } else {  // Remaining 20% chance to generate a purely random short-term message
        return generate_long_term_message();
    }
}

// Searches for a message in the cache using Trie
message_t *check_cache(const char *identifier) {
    message_t *message = (message_t *)search(cache.trie, (char *)identifier);
    if (message) {
        printf("[HIT] Message %s found in cache\n", identifier);

        // Simulate LRU by incrementing the hit count directly
        if (cache.current_policy == LRU) {
            printf("[LRU] Accessed message %s, hit count updated by search()\n", identifier);
        }
        return message;
    }
    printf("[MISS] Message %s not found in cache\n", identifier);
    return NULL;
}


// Inserts a message into the cache using the specified replacement policy
void insert_into_cache(const char *identifier, message_t *message) {
    // Check if the cache is full
    if (cache.trie->elements >= CACHE_SIZE) {
        if (cache.current_policy == RANDOM) {
            message_t *m = (message_t*)delete_random(cache.trie);
            printf("[CACHE] Randomly evicted message %s\n",m->identifier);
        } else if (cache.current_policy == LRU) {
            delete_min(cache.trie); // LRU eviction
            printf("[CACHE] Evicted least recently used message\n");
        } else {
            printf("insert_into_cache error. Illegal control path");
            exit(1);
        }
    }
    add_node(cache.trie, (void *)message, (char *)identifier);
    printf("[CACHE] Inserted message %s into cache\n", identifier);
}

// Ensure the messages directory exists
void ensure_messages_directory() {
    struct stat statbuf;
    if (stat("./messages", &statbuf) == -1) {
        if (mkdir("./messages", 0777) == -1) {
            perror("[ERROR] Failed to create messages directory");
            exit(1);
        } else {
            printf("[INIT] Created messages directory\n");
        }
    } else {
        printf("[INIT] Messages directory already exists\n");
    }
}

// Simulates cache behavior by performing accesses and tracking hit/miss ratios
void simulate_cache_behavior() {
    int hits = 0, misses = 0;
    srand(time(NULL));

    // Ensure messages directory exists before starting the simulation
    ensure_messages_directory();

    for (int i = 0; i < TOTAL_ACCESSES; i++) {
        char random_id[11];
        int message_id = weighted_random_message();
        snprintf(random_id, sizeof(random_id), "%010d", message_id);

        printf("[ACCESS] Attempting to access message %s\n", random_id);

        message_t *message = check_cache(random_id);
        if (message) {
            hits++;
        } else {
            misses++;
            // Attempt to retrieve the message from disk
            message = retrieve_msg(random_id);
            if (!message) {
                message = create_msg(random_id, time(NULL), "sender", "receiver", "This is a test message");
                store_msg(message);
            }
            insert_into_cache(message->identifier, message);
        }
    }

    printf("\n[STATS] Cache Hits: %d\n", hits);
    printf("[STATS] Cache Misses: %d\n", misses);
    printf("[STATS] Cache Hit Ratio: %.2f%%\n", (hits / (float)TOTAL_ACCESSES) * 100);
}

int main(int argc, char *argv[]) {
    init_message_pools();
    init_cache();
    // Check for command-line arguments to set policy
    if (argc > 1 && strcmp(argv[1], "random") == 0) {
        cache.current_policy = RANDOM;
        printf("Using RANDOM caching strategy\n");
    } else {
        cache.current_policy = LRU;
        printf("Using LRU caching strategy (default)\n");
    }

    
    simulate_cache_behavior();
    remove_test_set();
    return 0;
}
