#include "numtrie.h"
#include "message.h"
#include "message_bots.h"
#include <stdio.h>
#include "genrand.h"
#include <stdlib.h>

#define CACHESIZE
#define CACHE_SIZE 256
#define NUM_MESSAGES 1000

typedef enum {
    RANDOM,
    LRU
} replacement_policy_t;

// Weighted selection
int weighted_random_message() {
    srand((long)time(0));
    int selection = abs(rand()) % 100;
    printf("selected %d\n");
    if (selection < 50) {
        return generate_short_term_message();  // 50%
    } else if (selection < 80) {
        return generate_medium_term_message(); // 30%
    } else {
        return generate_long_term_message();   // 20%
    }
}


/*This function creates a spread of messages, with some repeating*/

void test_data_set(int (*data_set)(),replacement_policy_t policy){
    printf("---------------------------\n");
    if (policy == RANDOM){
        printf("Using RANDOM caching strategy\n");
    } else {
        printf("Using LRU caching strategy\n");
    }
    int hits =0;
    int misses = 0;
    message_t* record[NUM_MESSAGES];
    int record_counter = 0;
    numtrie_t* cache = init_numtrie();
    char id_str[11];
    int m_num;
    message_t* new_message;
    for (int i = 0;i<(NUM_MESSAGES);i++){
        m_num = data_set();
        sprintf(id_str,"%d",m_num);
        if (search(cache,id_str) != NULL){
            hits++;
            continue;
        } else { //if we miss in the cache
            if (cache->elements >= CACHE_SIZE){
                misses++; //We don't start counting misses until the cache is full
                if (policy == RANDOM){
                    delete_random(cache);
                } else if (policy == LRU){
                    delete_min(cache);
                } else {
                    printf("undefined control path in Main\n");
                    exit(1);
                }
            }
            new_message = retrieve_msg(id_str);
            record[record_counter++] = new_message; //store the message for freeing later
            add_node(cache,new_message,id_str);
        }
    }
    printf("Cache Hits: %d\n", hits);
    printf("Cache Misses: %d\n", misses);
    printf("Cache Hit Ratio: %.2f%%\n", (hits / (float)(hits + misses)) * 100); //The idea is that the 
    reset_bots();
    for (int i = 0;i<record_counter;i++){ //free messages
        free(record[i]);
    }
    free_trie(cache);
}   

int main(){
    get_test_set(NUM_MESSAGES);
    printf("--tests using weighted messages\n");
    //test_data_set(weighted_random_message,LRU);
    //test_data_set(weighted_random_message,RANDOM);
    //remove_test_set();
    // for(int i = 0;i<100;i++){
    //     printf("%d\n",rand_range(0,100));

    // }

    return 0;
}


