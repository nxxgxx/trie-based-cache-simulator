#include "message_bots.h"
#include <stdio.h>
#include <stdlib.h>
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
        printf("[INIT] Medium-term message ID: %d with access count: %d\n",
               medium_message_ids[i], medium_message_accesses[i]);
    }
    for (int i = 0; i < LONG_MESSAGE_COUNT; i++) {
        long_message_ids[i] = 800 + (rand() % 200);   // Long message range
        long_message_accesses[i] = 20 + (rand() % 31); // 20-50 times
        printf("[INIT] Long-term message ID: %d with access count: %d\n",
               long_message_ids[i], long_message_accesses[i]);
    }
}

// Generate a short-term message ID (purely random)
int generate_short_term_message() {
    return rand() % 200;
}

// Generate a medium-term message ID (biased clustering)
int generate_medium_term_message() {
    int index;
    int attempts = 0;
    do {
        index = rand() % MEDIUM_MESSAGE_COUNT;
        attempts++;
        if (attempts >= 1000) {
            medium_message_ids[index] = 200 + (rand() % 600);
            medium_message_accesses[index] = 3 + (rand() % 8);
            break;
        }
    } while (medium_message_accesses[index] <= 0);

    medium_message_accesses[index]--;

    if (medium_message_accesses[index] == 0) {
        medium_message_ids[index] = 200 + (rand() % 600);
        medium_message_accesses[index] = 3 + (rand() % 8);
    }

    return medium_message_ids[index];
}

// Generate a long-term message ID (consistent recurrence)
int generate_long_term_message() {
    int index;
    int attempts = 0;
    do {
        index = rand() % LONG_MESSAGE_COUNT;
        attempts++;
        if (attempts >= 1000) {
            long_message_ids[index] = 800 + (rand() % 200);
            long_message_accesses[index] = 10 + (rand() % 11);
            break;
        }
    } while (long_message_accesses[index] <= 0);

    long_message_accesses[index]--;

    if (long_message_accesses[index] == 0) {
        long_message_ids[index] = 800 + (rand() % 200);
        long_message_accesses[index] = 10 + (rand() % 11);
    }

    return long_message_ids[index];
}

int weighted_random_message() {
    int selection = rand() % 100;
    if (selection < 50) {
        return generate_short_term_message();   // Reduced from 80% to 50%
    } else if (selection < 80) {
        return generate_medium_term_message();  // Increased from 15% to 30%
    } else {
        return generate_long_term_message();    // Increased from 5% to 20%
    }
}
