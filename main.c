#include "numtrie.h"
#include "message.h"
#include "message_bots.h"
#include <stdio.h>
#include "genrand.h"
#include <stdlib.h>

#define NUM_MESSAGES 1000 //The number of itterations to run.
#define CACHE_SIZE 100 //The size of the cache

/*  --README--
Createing a balanced cache requires a tradeoff between the speeds of 
1. delete_random() 
2. delete_min() 
3. update() 
4. find()
5. add()

Let us consider a few data structures, and their relative performance.

A simple structure to consider might be an unsorted array
5. add() - This would be one of the easiest opperations. We could either do the doubling trick which
    would mean log(n) additions or on startup allocate the whole array, which would get adding to log(n)
4. find() - Finding would be long. We'd have to cycle through the whole array. This would be O(n)
2. delete_random() - Picking a random entry would be easy. Because we'll only ever delete when the 
    Queue is full, we can keep that index to fill later. This would mean that this could be O(1)
3. delete_min() - Another o(n) operation, because we have to find the minimum access. We could reduce the speed 
by keeping a minheap
1. update() - Another o(n) opperation because we'd have to find the element first

One thing we could take from this is that the floor of performance we could expect would be O(n) for operations. 

If we thought that we were acessing much more than we were deleting, a hash-map could make sense. We'd gain 
    O(1) find() opperations, at the cost of O(n) update operations. With message numbers as the obvious key,
    We should be concerned about bunching causing the hashmap to work at closer to O(n) access

Another sensible option would be an AVL tree. 
    We'd definitly want to use an AVL tree and not a binary tree, to prevent the drift from Log(n) -> o(n)
    that happens when a tree becomes unbalanced.
    This would let us get log(n) operations all around - a strict improvement on the unsorted array.

Ultimately we went with a subset of an avl tree - a trie. 
    The lookup time of a trie is log(n) of the length of a lookup. If we're using base 10 numbers
    for that lookup, the means we're looing at log_10 (n) While this is not big O faster than a tree,
    it is faster. It also has a speed perk for when the cache size is much smaller than the overall sample size. 
    To find a message is not in a binary tree, we'll always have to decend all the way down the tree. In a trie,
    As soon as we find a node that's not existant, we can return that the node is not there.
        E.G if our tree looks like h -> 1 ...
                                     -> 2 ...
                                     -> null
                                     -> null
                                     ...
        And we look up message "61293120910593190480935802938402394829034", at the first number, we'll be able
        to conclude it's not there.
    this marginal speed comes at a space cost; the bottom row of a trie is always bottom_elements * 10 emptypointerarrays.
    There are situations where this extra speed is not worth the space; this will be dependant the individual use case.
*/



typedef enum {
    RANDOM,
    LRU
} replacement_policy_t;

// Weighted selection
int weighted_random_message() {
    int selection = rand() % 100;
    if (selection < 95) {
        return generate_long_term_message();  // 50%
    } else if (selection < 96) {
        return generate_medium_term_message(); // 30%
    } else {
        return generate_short_term_message();    // 20%
    }
}

/**/
int random_message(){
    return rand_range(1,NUM_MESSAGES);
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
    int misses =0;
    reset_bots();
    init_message_pools();
    message_t* record[NUM_MESSAGES];
    int record_counter = 0;
    numtrie_t* cache = init_numtrie();
    char id_str[11];
    int m_num;
    message_t* new_message;
    for (int i = 0;i<(NUM_MESSAGES);i++){
        m_num = data_set();
        sprintf(id_str,"%d",m_num);
        // printf("searching for message %s\n",id_str);
        if ((new_message = search(cache,id_str)) != NULL){
            // printf("Acessed message %s\n",new_message);
            hits++;
            continue;
        } else { //if we miss in the cache
            misses++;
            // printf("missed message %s\n",id_str);
            if (cache->elements >= CACHE_SIZE){
                 //We don't start counting misses until the cache is full
                if (policy == RANDOM){
                    new_message = delete_random(cache);
                    // printf("randomly deleted %s\n",new_message->identifier);
                } else if (policy == LRU){
                    new_message = delete_min(cache);
                    // printf("deleted min %s\n",new_message->identifier);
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
    printf("Cache Hit Ratio: %.2f%%\n", (hits / (float)(NUM_MESSAGES)) * 100); //The idea is that the 
    for (int i = 0;i<record_counter;i++){ //free messages
        free(record[i]);
    }
    free_trie(cache);
}   

int main(){
    get_test_set(NUM_MESSAGES);
    printf("--------RANDOM MESSAGE DATA SET-------\n");
    test_data_set(random_message,LRU);
    test_data_set(random_message,RANDOM);
    printf("-------WEIGHTED MESSAGE DATA SET------\n");
    test_data_set(weighted_random_message,LRU);
    test_data_set(weighted_random_message,RANDOM);
    remove_test_set();
    return 0;
}


