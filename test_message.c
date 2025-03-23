#include "message.h"
#include "stdio.h"
#include <string.h>


void test_retrieve_data(int test_number,char *data,char *expected_result){
    if (strcmp(data,expected_result) == 0){
        printf("test %d passed\n",test_number);
    } else {
        printf("search test %d failed. Expected %s but recieved %s\n",test_number,expected_result,data);
    }
}

void test_write(){
    message_t *message = create_msg("666",time(NULL),"200","300","I like fish");
    store_msg(message);
    printf("write test passed\n");
}

void test_read(){
    message_t *msg = retrieve_msg("666");
    int test_counter = 1;
    test_retrieve_data(test_counter++,msg->identifier,"666");
    test_retrieve_data(test_counter++,msg->message,"I like fish");
    test_retrieve_data(test_counter++,msg->sender,"200");
    test_retrieve_data(test_counter++,msg->reciever,"300");
}


int main(){
    test_write();
    test_read();
    return 0;
}
