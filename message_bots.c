#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "message_bots.h"

#define IMMEDIATE_PROB 80  // Probability of accessing recent messages (0-199)
#define SHORT_TERM_PROB 15    // Probability of accessing short-term messages (200-799)
#define LONG_TERM_PROB 5      // Probability of accessing long-term messages (800-999)

// Generate a random message ID based on the bot type
int generate_message_id(bot_type_t bot_type) {
    // int selection = rand() % 1000;
    int message_id;

    switch (bot_type) {
        case IMMEDIATE:
            message_id = rand() % 200;  // Pick from recent messages (0-199)
            break;
        case SHORT_TERM:
            message_id = 200 + (rand() % 600);  // Pick from short-term messages (200-799)
            break;
        case LONG_TERM:
            message_id = 800 + (rand() % 200);  // Pick from long-term messages (800-999)
            break;
        default:
            message_id = rand() % 1000;  // Fallback to random ID
            break;
    }
    return message_id;
}

// Generate a random message ID with weighted probability
int weighted_random_message() {
    int selection = rand() % 100;
    if (selection < IMMEDIATE_PROB) {
        return generate_message_id(IMMEDIATE);
    } else if (selection < IMMEDIATE_PROB + SHORT_TERM_PROB) {
        return generate_message_id(SHORT_TERM);
    } else {
        return generate_message_id(LONG_TERM);
    }
}
