#ifndef message_h
#define message_h

#include <time.h>
#include <stdbool.h>

typedef struct message {
    char identifier[11];
    time_t time_sent;
    char sender[11];
    char receiver[11];
    bool received;
    char message[976];
} message_t;

void store_msg(message_t* msg);
message_t* retrieve_msg(char identifier[11]);
message_t* create_msg(char identifier[11], time_t time_sent, char sender[11], char receiver[11], char message[976]);
void remove_test_set();
void get_test_set(int max);

char* itos(int num);

#endif
