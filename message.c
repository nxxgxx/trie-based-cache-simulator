#include <time.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "genrand.h"

#include <sys/types.h> // for use with stat
#include <sys/stat.h>
#include <unistd.h>

#include <dirent.h> //used for getting directory nmaes

typedef struct message{
    char identifier[11];
    time_t time_sent;
    char sender[11];
    char reciever[11];
    bool recieved;
    char message[976];
}message_t;

static void get_address(char *message,char *dest){
    strcpy(dest,"./messages/");
    strcat(dest,message);
}




char *extract_data(char *line, char* header, int exp_length);

/* This is a more secure version of strcpy that both pads the copy with 0s,
and copies from the source to the destination */
static void limited_cpy(char* source, char* destination, int lim, bool pad) {
    int len = strlen(source);
    int counter = 0;
    if ((len < lim) && (pad)) {
        for (int i = 0; i < (lim - len); i++) {
    if ((len < lim) && (pad)) {
        for (int i = 0; i < (lim - len); i++) {
            destination[counter] = '0';
        }
    }
    for (int i = 0; i < (lim - counter); i++) {
    for (int i = 0; i < (lim - counter); i++) {
        destination[counter++] = source[i];
        if (source[i] == '\0') { // early exit if message ends early.
        if (source[i] == '\0') { // early exit if message ends early.
            break;
        }
    }
}

/*Helper function to delete all messages saved to disk*/
void remove_test_set(){
    char* dir = "./messages";
    DIR *messages;
    struct dirent *entry;
    messages = opendir(dir);
    if (messages == NULL){
        printf("Could not open message directory");
        exit(1);
    }
    char remove_dir[25];
    while(((entry = readdir(messages)) != NULL)){
        printf("removing %s\n",entry->d_name);
        get_address(entry->d_name,remove_dir);
        remove(remove_dir);
    }
    closedir(messages);
    remove("./messages");
}



/*creates*/
message_t* create_msg(char identifier[11],time_t time_sent,char sender[11],
    char reciever[11],char message[976]){
        message_t *msg = (message_t*)malloc(sizeof(message_t));
    limited_cpy(identifier,msg->identifier,11,true);
    msg->time_sent = time_sent;
    limited_cpy(sender, msg->sender, 11, true);
    limited_cpy(reciever, msg->reciever, 11, true);
    limited_cpy(sender, msg->sender, 11, true);
    limited_cpy(reciever, msg->reciever, 11, true);
    msg->recieved = false;
    limited_cpy(message, msg->message, 976, false);
    limited_cpy(message, msg->message, 976, false);
    return msg;
}


void store_msg(message_t* msg) {
    // get the message in terms of .messages/{msgid}
    char dir[25];
    get_address(msg->identifier,dir);
    //strcat(dir,".txt");
    //printf("--%s\n",dir);
    // check to see if the directory is made
    struct stat statbuf;
    if (stat("./messages", &statbuf) == -1) {
        mkdir("./messages", 0777);
    if (stat("./messages", &statbuf) == -1) {
        mkdir("./messages", 0777);
    }
    
    FILE *file = fopen(dir,"w");
    if (file == NULL){
        printf("Failed to open file");
        exit(1);
    }
    //printf("File opened\n");   
    fprintf(file,"identifier: %s\n",msg->identifier);
    fprintf(file,"time_sent: %ld\n",msg->time_sent);
    fprintf(file,"sender: %s\n",msg->sender);
    fprintf(file,"reciever: %s\n",msg->reciever);
    fprintf(file,"recieved: %d\n",msg->recieved);
    fprintf(file,"message: %s\n",msg->message);
    
    
    fclose(file);
    // printf("Exiting function\n");
}

/*generates a test set of messages to work with*/
void get_test_set(int max){
    message_t* msg;
    char id[11];
    char sender[11] = "666";
    char reciever[11] = "667";
    char message[900];
    for (int i = 1;i<=max;i++){

        sprintf(id,"%d\0",i);
        // printf("ID: %s\n",id);
        sprintf(sender,"%lld",rand_range(0,99999));
        // printf("Sender: %s\n",sender);
        sprintf(reciever,"%lld",rand_range(0,99999));
        // printf("Reciever: %s\n",reciever);
        // printf("-- id: %s sender:%s reciever:%s\n",id,sender,reciever);
        random_string(rand_range(0,900),message);
        msg = create_msg(id,time(NULL),sender,reciever,message);
        store_msg(msg);
        
        free(msg);
    }
}

/* the goal of this function is to turn data from disk into a message struct */
message_t *retrieve_msg(char identifier[11]) {
    char terms[15][15] = {"identifier: ", "time_sent: ", "sender: ", "reciever: ", "recieved: ", "message: "};
    int expected_sizes[6] = {11, 11, 11, 11, 1, 976}; // see extract_data function for type explanations
    char *data[6];
    char dir[25];
    get_address(identifier,dir);
    FILE* f = fopen(dir,"r");
    if (f == NULL){
        return NULL;
    }
    printf("[DEBUG] File opened for reading: %s\n", dir); // Nat ADDED DEBUGGING

    printf("[DEBUG] File opened for reading: %s\n", dir); // Nat ADDED DEBUGGING

    char buffer[1024];
    for (int i = 0; i < 6; i++) {
        fgets(buffer, 1024, f);
        data[i] = extract_data(buffer, terms[i], expected_sizes[i]);
    for (int i = 0; i < 6; i++) {
        fgets(buffer, 1024, f);
        data[i] = extract_data(buffer, terms[i], expected_sizes[i]);
    }
    message_t* message = create_msg(data[0], (time_t)strtol(data[1], NULL, 10), 
                                    data[2], data[3], data[5]);
    if (strcmp(data[4], "1") == 0) {
    message_t* message = create_msg(data[0], (time_t)strtol(data[1], NULL, 10), 
                                    data[2], data[3], data[5]);
    if (strcmp(data[4], "1") == 0) {
        message->recieved = true;
    } else {
        message->recieved = false;
    }
    for (int i = 0; i < 6; i++) {
    for (int i = 0; i < 6; i++) {
        free(data[i]);
    }
    fclose(f);
    printf("[DEBUG] Successfully read message from file: %s\n", dir); // Nat ADDED DEBUGGING
    fclose(f);
    printf("[DEBUG] Successfully read message from file: %s\n", dir); // Nat ADDED DEBUGGING
    return message;
}





/*In order to better size the ammount of data, we also send along a number representing
The expected size of the object*/
char *extract_data(char *line, char*header ,int exp_length){
    int len = strlen(header);
    int c = 0;
    // verify header guard
    for (int i = 0; i < len; i++) {
        if (line[c] == header[c]) {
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
    for (int i = 0; i < exp_length; i++) {
        if (line[c + i] == '\n') {
            break;
        }
        data[i] = line[c + i];
    }
    return data;
}
