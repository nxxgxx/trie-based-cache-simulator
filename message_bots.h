#ifndef MESSAGE_BOTS_H
#define MESSAGE_BOTS_H

// Enum for different bot types
typedef enum {
    IMMEDIATE,  // Immediate response bot (recent messages)
    SHORT_TERM, // Short-term check bot (mid-term messages)
    LONG_TERM   // Long-term used bot (long-term messages)
} bot_type_t;

// Function prototypes
int generate_short_term_message();
int generate_medium_term_message();
int generate_long_term_message();
int weighted_random_message();
void init_message_pools();

#endif