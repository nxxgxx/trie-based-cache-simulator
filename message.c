#include <time.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include <sys/types.h> // for use with stat
#include <sys/stat.h>
#include <unistd.h>

typedef struct message{
    char identifier[11];
    time_t time_sent;
    char sender[11];
    char reciever[11];
    bool recieved;
    char message[976];
} message_t;

char *extract_data(char *line, char* header, int exp_length);

/* This is a more secure version of strcpy that both pads the copy with 0s,
and copies from the source to the destination */
static void limited_cpy(char* source, char* destination, int lim, bool pad) {
    int len = strlen(source);
    int counter = 0;
    if ((len < lim) && (pad)) {
        for (int i = 0; i < (lim - len); i++) {
            destination[counter] = '0';
        }
    }
    for (int i = 0; i < (lim - counter); i++) {
        destination[counter++] = source[i];
        if (source[i] == '\0') { // early exit if message ends early.
            break;
        }
    }
}

/* creates */
message_t* create_msg(char identifier[11], time_t time_sent, char sender[11],
    char reciever[11], char message[976]) {
    message_t *msg = (message_t*)malloc(sizeof(message_t));
    limited_cpy(identifier, msg->identifier, 11, true);
    msg->time_sent = time_sent;
    limited_cpy(sender, msg->sender, 11, true);
    limited_cpy(reciever, msg->reciever, 11, true);
    msg->recieved = false;
    limited_cpy(message, msg->message, 976, false);
    return msg;
}

static void get_address(char *message, char *dest) {
    strcpy(dest, "./messages/");
    // strcat(dest, message); NAT COMMENT OUT
    snprintf(dest + strlen(dest), 25 - strlen(dest), "%s", message); // NAT DEBUGGING
    printf("[DEBUG] Generated file path: %s\n", dest); // Nat ADDED DEBUGGING
}

void store_msg(message_t* msg) {
    // get the message in terms of .messages/{msgid}
    char dir[25];
    get_address(msg->identifier, dir);
    printf("[DEBUG] Storing message to path: %s\n", dir); // Nat ADDED DEBUGGING

    // check to see if the directory is made
    struct stat statbuf;
    if (stat("./messages", &statbuf) == -1) {
        mkdir("./messages", 0777);
    }

    FILE *file = fopen(dir, "w");
    if (file == NULL) {
        perror("[ERROR] Failed to open file for writing"); // Nat ADDED DEBUGGING
        exit(1);
    }
    printf("[DEBUG] File opened successfully: %s\n", dir); // Nat ADDED DEBUGGING

    fprintf(file, "identifier: %s\n", msg->identifier);
    fprintf(file, "time_sent: %ld\n", msg->time_sent);
    fprintf(file, "sender: %s\n", msg->sender);
    fprintf(file, "reciever: %s\n", msg->reciever);
    fprintf(file, "recieved: %d\n", msg->recieved);
    fprintf(file, "message: %s\n", msg->message);
    
    fclose(file);
    printf("[DEBUG] Finished writing to file: %s\n", dir); // Nat ADDED DEBUGGING
}

/* the goal of this function is to turn data from disk into a message struct */
message_t *retrieve_msg(char identifier[11]) {
    char terms[15][15] = {"identifier: ", "time_sent: ", "sender: ", "reciever: ", "recieved: ", "message: "};
    int expected_sizes[6] = {11, 11, 11, 11, 1, 976}; // see extract_data function for type explanations
    char *data[6];
    char dir[25];
    get_address(identifier, dir);

    // Check if file exists before attempting to read
    if (access(dir, F_OK) == -1) {
        printf("[ERROR] Message file does not exist: %s\n", dir); // Nat ADDED DEBUGGING
        return NULL;
    }
    
    FILE* f = fopen(dir, "r");
    if (f == NULL) {
        perror("[ERROR] Failed to open file for reading"); // Nat ADDED DEBUGGING
        exit(1);
    }
    printf("[DEBUG] File opened for reading: %s\n", dir); // Nat ADDED DEBUGGING

    char buffer[1024];
    for (int i = 0; i < 6; i++) {
        fgets(buffer, 1024, f);
        data[i] = extract_data(buffer, terms[i], expected_sizes[i]);
    }
    message_t* message = create_msg(data[0], (time_t)strtol(data[1], NULL, 10), 
                                    data[2], data[3], data[5]);
    if (strcmp(data[4], "1") == 0) {
        message->recieved = true;
    } else {
        message->recieved = false;
    }
    for (int i = 0; i < 6; i++) {
        free(data[i]);
    }
    fclose(f);
    printf("[DEBUG] Successfully read message from file: %s\n", dir); // Nat ADDED DEBUGGING
    return message;
}

/* In order to better size the amount of data, we also send along a number representing
   the expected size of the object */
char *extract_data(char *line, char* header, int exp_length) {
    int len = strlen(header);
    int c = 0;
    // verify header guard
    for (int i = 0; i < len; i++) {
        if (line[c] == header[c]) {
            c++;
            continue;
        }
        printf("Message in incorrect format\n");
        exit(1);
    }
    char* data = (char*)malloc(sizeof(char) * exp_length);
    for (int i = 0; i < exp_length; i++) {
        if (line[c + i] == '\n') {
            break;
        }
        data[i] = line[c + i];
    }
    return data;
}
