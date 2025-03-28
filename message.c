#include <time.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "genrand.h"

#include <sys/types.h> // for use with stat
#include <sys/stat.h>
#include <unistd.h>

#include <dirent.h> //used for getting directory names

typedef struct message{
    char identifier[11];
    time_t time_sent;
    char sender[11];
    char receiver[11];
    bool received;
    char message[976];
}message_t;

static void get_address(char *message, char *dest) {
    strcpy(dest, "./messages/");
    strcat(dest, message);
}

char *extract_data(char *line, char *header, int exp_length);

/* Secure version of strcpy that pads the copy with 0s if necessary */
static void limited_cpy(char* source, char* destination, int lim, bool pad) {
    int len = strlen(source);
    int counter = 0;
    if (len < lim && pad) {
        for (int i = 0; i < (lim - len); i++) {
            destination[counter++] = '0';
        }
    }
    for (int i = 0; i < len; i++) {
        destination[counter++] = source[i];
        if (source[i] == '\0') { // early exit if message ends early.
            break;
        }
    }
}

/* Helper function to delete all messages saved to disk */
void remove_test_set() {
    char *dir = "./messages";
    DIR *messages;
    struct dirent *entry;
    messages = opendir(dir);
    if (messages == NULL) {
        printf("Could not open message directory\n");
        exit(1);
    }
    char remove_dir[25];
    while ((entry = readdir(messages)) != NULL) {
        printf("Removing %s\n", entry->d_name);
        get_address(entry->d_name, remove_dir);
        remove(remove_dir);
    }
    closedir(messages);
    remove("./messages");
}

message_t* create_msg(char identifier[11], time_t time_sent, char sender[11], char receiver[11], char message[976]) {
    message_t *msg = (message_t*)malloc(sizeof(message_t));
    limited_cpy(identifier, msg->identifier, 11, true);
    msg->time_sent = time_sent;
    limited_cpy(sender, msg->sender, 11, true);
    limited_cpy(receiver, msg->receiver, 11, true);
    msg->received = false;
    limited_cpy(message, msg->message, 976, false);
    return msg;
}

void store_msg(message_t* msg) {
    char dir[25];
    get_address(msg->identifier, dir);
    struct stat statbuf;
    if (stat("./messages", &statbuf) == -1) {
        mkdir("./messages", 0777);
    }
    FILE *file = fopen(dir, "w");
    if (file == NULL) {
        printf("Failed to open file\n");
        exit(1);
    }
    fprintf(file, "identifier: %s\n", msg->identifier);
    fprintf(file, "time_sent: %ld\n", msg->time_sent);
    fprintf(file, "sender: %s\n", msg->sender);
    fprintf(file, "receiver: %s\n", msg->receiver);
    fprintf(file, "received: %d\n", msg->received);
    fprintf(file, "message: %s\n", msg->message);
    fclose(file);
}
