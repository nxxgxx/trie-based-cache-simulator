#include "message_bots.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MEDIUM_MESSAGE_COUNT 5
#define LONG_MESSAGE_COUNT 5

static int message_number = 1;

// Medium-term message pool
int medium_message_ids[MEDIUM_MESSAGE_COUNT];
int medium_message_accesses[MEDIUM_MESSAGE_COUNT];
int current_medium_index =0 ;

// Long-term message pool
int long_message_ids[LONG_MESSAGE_COUNT];
int long_message_accesses[LONG_MESSAGE_COUNT];
int current_long_index = 0;

// Initialize message pools
void init_message_pools() {
    srand(time(NULL));
    for (int i = 0; i < MEDIUM_MESSAGE_COUNT; i++) {
        medium_message_ids[i] = 200 + (rand() % 600);
        medium_message_accesses[i] = 3 + (rand() % 8); // Medium-term: 3-10 accesses
        printf("[INIT] Medium-term message ID: %d with access count: %d\n",
               medium_message_ids[i], medium_message_accesses[i]);
    }
    for (int i = 0; i < LONG_MESSAGE_COUNT; i++) {
        long_message_ids[i] = 800 + (rand() % 200);
        long_message_accesses[i] = 10 + (rand() % 11); // Long-term: 10-20 accesses
        printf("[INIT] Long-term message ID: %d with access count: %d\n",
               long_message_ids[i], long_message_accesses[i]);
    }
}

// Generate a short-term message ID
int generate_short_term_message() {
    return message_number++;
}

// Generate medium-term message ID (simplified)
int generate_medium_term_message() {
    if (medium_message_accesses[current_medium_index] <= 0) {
        medium_message_ids[current_medium_index] = message_number++;
        medium_message_accesses[current_medium_index] = 3 + (rand() % 8);
    }
    int id = medium_message_ids[current_medium_index];
    medium_message_accesses[current_medium_index]--;

    current_medium_index = (current_medium_index + 1) % MEDIUM_MESSAGE_COUNT;

    return id;
}

// Generate long-term message ID (simplified)
int generate_long_term_message() {
    if (long_message_accesses[current_long_index] <= 0) {
        long_message_ids[current_long_index] = message_number++;
        long_message_accesses[current_long_index] = 10 + (rand() % 11);
    }
    int id = long_message_ids[current_long_index];
    long_message_accesses[current_long_index]--;

    current_long_index = (current_long_index + 1) % LONG_MESSAGE_COUNT;

    return id;
}


// Weighted selection
int weighted_random_message() {
    int selection = rand() % 100;
    if (selection < 50) {
        return generate_short_term_message();  // 50%
    } else if (selection < 80) {
        return generate_medium_term_message(); // 30%
    } else {
        return generate_long_term_message();   // 20%
    }
}
