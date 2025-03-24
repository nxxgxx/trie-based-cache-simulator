#include "message.h"
#include "numtrie.h"
#include "genrand.h"
#include "message_bots.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define CACHE_SIZE 256
#define TOTAL_ACCESSES 1000

// Replacement policy enum
typedef enum {
    RANDOM,
    LRU
} replacement_policy_t;

// Cache structure
typedef struct {
    char identifiers[CACHE_SIZE][11];
    message_t *messages[CACHE_SIZE];
    int access_order[CACHE_SIZE];
} cache_t;

cache_t cache;
numtrie_t *message_store;
replacement_policy_t current_policy = LRU;

// Function prototypes
message_t* create_msg(char identifier[11], time_t time_sent, char sender[11], char receiver[11], char message[976]);
void* search(numtrie_t* trie, char* sequence);
void init_cache();
message_t *check_cache(const char *identifier);
void insert_into_cache(const char *identifier, message_t *message);
void update_lru(int index);
int find_lru_index();

void init_cache() {
    for (int i = 0; i < CACHE_SIZE; i++) {
        cache.messages[i] = NULL;
        cache.access_order[i] = i;
    }
}

message_t *check_cache(const char *identifier) {
    for (int i = 0; i < CACHE_SIZE; i++) {
        if (cache.messages[i] && strcmp(cache.identifiers[i], identifier) == 0) {
            if (current_policy == LRU) {
                update_lru(i);
            }
            return cache.messages[i];
        }
    }
    return NULL;
}

void insert_into_cache(const char *identifier, message_t *message) {
    int replace_index;

    if (current_policy == RANDOM) {
        replace_index = rand() % CACHE_SIZE;
    } else { // LRU
        replace_index = find_lru_index();
    }

    cache.messages[replace_index] = message;
    strncpy(cache.identifiers[replace_index], identifier, 11);
    update_lru(replace_index);
}

void update_lru(int index) {
    int pos = -1;
    for (int i = 0; i < CACHE_SIZE; i++) {
        if (cache.access_order[i] == index) {
            pos = i;
            break;
        }
    }
    if (pos == -1) return;

    for (int i = pos; i > 0; i--) {
        cache.access_order[i] = cache.access_order[i - 1];
    }
    cache.access_order[0] = index;
}

int find_lru_index() {
    return cache.access_order[CACHE_SIZE - 1];
}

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
            printf("[DEBUG] Cache hit for ID: %s\n", random_id);
        } else {
            misses++;
            printf("[DEBUG] Cache miss for ID: %s\n", random_id);
            message = (message_t *)search(message_store, random_id);
            if (message) {
                insert_into_cache(random_id, message);
                printf("[DEBUG] Inserted message ID: %s\n", random_id);
            }
        }
    }

    printf("Cache Hits: %d\n", hits);
    printf("Cache Misses: %d\n", misses);
    printf("Cache Hit Ratio: %.2f%%\n", (hits / (float)TOTAL_ACCESSES) * 100);
}

int main(int argc, char *argv[]) {
    init_message_pools();

    if (argc > 1 && strcmp(argv[1], "random") == 0) {
        current_policy = RANDOM;
        printf("Using RANDOM caching strategy\n");
    } else {
        current_policy = LRU;
        printf("Using LRU caching strategy (default)\n");
    }

    message_store = init_numtrie();
    init_cache();

    for (int i = 0; i < 1000; i++) {
        char id[11];
        snprintf(id, sizeof(id), "%010d", i);
        message_t *msg = create_msg(id, time(NULL), "sender", "receiver", "test message");
        add_node(message_store, msg, id);
    }

    simulate_cache_behavior();

    free_trie(message_store);
    return 0;
}
