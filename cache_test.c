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
    cache.current_policy = LRU;
}

// Searches for a message in the cache using Trie
message_t *check_cache(const char *identifier) {
    message_t *message = (message_t *)search(cache.trie, (char *)identifier);
    if (message) {
        return message;
    }
    return NULL;
}

// Inserts a message into the cache using the specified replacement policy
void insert_into_cache(const char *identifier, message_t *message) {
    // If the cache is full, apply the chosen replacement policy
    if (cache.trie->elements >= TOTAL_ACCESSES) {
        if (cache.current_policy == RANDOM) {
            delete_random(cache.trie);
        } else { // LRU
            delete_min(cache.trie);
        }
    }
    add_node(cache.trie, (void *)message, (char *)identifier);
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
            printf("[HIT] Message %s found in cache\n", random_id);
        } else {
            misses++;
            printf("[MISS] Message %s not found in cache, attempting retrieval\n", random_id);

            // Attempt to retrieve the message from disk
            message = retrieve_msg(random_id);
            if (!message) {
                // If message retrieval fails, create and store the message
                message = create_msg(random_id, time(NULL), "sender", "receiver", "This is a test message");
                if (message) {
                    printf("[STORE] Storing message %s to disk\n", random_id);
                    store_msg(message);
                    printf("[STORE] Stored message %s to disk\n", random_id);

                    // Immediate retrieval test after storing
                    printf("[RETRIEVE] Verifying stored message %s\n", random_id);
                    message_t *verify_message = retrieve_msg(random_id);
                    if (verify_message) {
                        printf("[VERIFY] Successfully retrieved stored message %s right after storing\n", random_id);
                    } else {
                        printf("[ERROR] Failed to retrieve message %s right after storing\n", random_id);
                    }
                } else {
                    printf("[ERROR] Could not create message %s\n", random_id);
                    continue;
                }
            } else {
                printf("[RETRIEVE] Successfully retrieved message %s from disk\n", random_id);
            }
            // Insert the newly retrieved or created message into the cache
            insert_into_cache(random_id, message);
        }
    }

    printf("Cache Hits: %d\n", hits);
    printf("Cache Misses: %d\n", misses);
    printf("Cache Hit Ratio: %.2f%%\n", (hits / (float)TOTAL_ACCESSES) * 100);
}

int main(int argc, char *argv[]) {
    init_message_pools();

    // Check for command-line arguments to set policy
    if (argc > 1 && strcmp(argv[1], "random") == 0) {
        cache.current_policy = RANDOM;
        printf("Using RANDOM caching strategy\n");
    } else {
        cache.current_policy = LRU;
        printf("Using LRU caching strategy (default)\n");
    }

    init_cache();
    simulate_cache_behavior();

    return 0;
}
