#ifndef MESSAGE_BOTS_H
#define MESSAGE_BOTS_H

// Enum for different bot types
typedef enum {
    IMMEDIATE,  // Immediate response bot (recent messages)
    SHORT_TERM, // Short-term check bot (mid-term messages)
    LONG_TERM   // Long-term used bot (long-term messages)
} bot_type_t;

// Function prototypes for message bots
int generate_message_id(bot_type_t bot_type);
int weighted_random_message();

#endif // MESSAGE_BOTS_H