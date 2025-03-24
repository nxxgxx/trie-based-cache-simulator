#include "message_bots.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MEDIUM_MESSAGE_COUNT 5
#define LONG_MESSAGE_COUNT 5

// Medium-term message pool
int medium_message_ids[MEDIUM_MESSAGE_COUNT];
int medium_message_accesses[MEDIUM_MESSAGE_COUNT];

// Long-term message pool
int long_message_ids[LONG_MESSAGE_COUNT];
int long_message_accesses[LONG_MESSAGE_COUNT];

// Initialize medium and long-term message pools
void init_message_pools() {
    srand(time(NULL));
    for (int i = 0; i < MEDIUM_MESSAGE_COUNT; i++) {
        medium_message_ids[i] = 200 + (rand() % 600);  // Medium message range
        medium_message_accesses[i] = 10 + (rand() % 15); // 10-25 times
    }
    for (int i = 0; i < LONG_MESSAGE_COUNT; i++) {
        long_message_ids[i] = 800 + (rand() % 200);   // Long message range
        long_message_accesses[i] = 20 + (rand() % 31); // 20-50 times
    }
}

// Generate a short-term message ID (purely random)
int generate_short_term_message() {
    return rand() % 200;
}

// Generate a medium-term message ID (biased clustering)
int generate_medium_term_message() {
    int index = rand() % MEDIUM_MESSAGE_COUNT;
    if (medium_message_accesses[index] > 0) {
        medium_message_accesses[index]--;
        return medium_message_ids[index];
    } else {
        // Replace with a new medium message when access count is depleted
        medium_message_ids[index] = 200 + (rand() % 600);
        medium_message_accesses[index] = 3 + (rand() % 8); // Reset access count
        return medium_message_ids[index];
    }
}

// Generate a long-term message ID (consistent recurrence)
int generate_long_term_message() {
    int index = rand() % LONG_MESSAGE_COUNT;
    if (long_message_accesses[index] > 0) {
        long_message_accesses[index]--;
        return long_message_ids[index];
    } else {
        // Replace with a new long message when access count is depleted
        long_message_ids[index] = 800 + (rand() % 200);
        long_message_accesses[index] = 10 + (rand() % 11); // Reset access count
        return long_message_ids[index];
    }
}

// Generate a message ID with weighted probability
int weighted_random_message() {
    int selection = rand() % 100;
    if (selection < 80) {
        return generate_short_term_message();   // 80% chance for short-term
    } else if (selection < 95) {
        int mid_id = generate_medium_term_message();
        printf("[DEBUG] Medium-term message ID: %d\n", mid_id);
        return mid_id;   // 15% chance for medium-term
    } else {
        int long_id = generate_long_term_message();
        printf("[DEBUG] Long-term message ID: %d\n", long_id);
        return long_id;   // 5% chance for long-term
    }
}


