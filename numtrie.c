#include <stdbool.h>
#include <stdlib.h> //used to dynamically allocate the numtrie node
#include <string.h> //used to find the length of the sequence passed into the trie
#include <stdio.h> //used for error messages
#include <limits.h>
#include "genrand.h"

#define MAXDEPTH 10 //The maximum depth of a trie
//This is a trie that holds any sort of data, where the data is accessed by a series of number
typedef struct numtrie_t
{
    int elements;
    struct numtrie_t* parent;
    struct numtrie_t* children[10];
    int min_child_hits;
    int my_hits;
    bool has_entry;
    void* data;
} numtrie_t;

static numtrie_t* init_numtrie_helper(numtrie_t* head){
    numtrie_t* node = (numtrie_t*)malloc(sizeof(numtrie_t));
    node->elements = 0;
    node->parent = head;
    for (int i = 0; i<10; i++){ //set children to be null
        node->children[i] = NULL;
    }
    node->min_child_hits = 0;
    node->my_hits = (head == NULL) ? INT_MAX : 0; //we never want the root to be the least child hits.
    node->has_entry = false;
    return node;
}

/*Creates the head of a numtrie*/
numtrie_t* init_numtrie(){
    return init_numtrie_helper(NULL);
}


void free_trie(numtrie_t* trie){
    if (trie == NULL){ //base case
        return;
    }
    for (int i=0;i<10;i++){
        free_trie(trie->children[i]);
    }
    
    free(trie);
}

/* Adds a node to a trie with a sequence code. 

Think of every node in the trie as a node with 10 children, each with a name 0,1...9
For each digit in the sequence, we access that node. If at any point the entry where the next node should be
is NULL, we know that the entry is not in the Trie. This allows us to access each element in o(sequence) time, and
in optimal cercumstances, less

trie - the numtrie to add the data to
data - a pointer to the data to store in the trie
sequence - the sequence of numbers to access the location in the trie
*/
int add_node(numtrie_t* trie,void* data,char* sequence){
    int depth = strlen(sequence);
    if (depth > MAXDEPTH){
        printf("Sequence code %s is greater than max depth of MAXDEPTH\n",sequence);
        exit(1);
    }
    int code;
    trie->elements++; //modifiy the total number of elements in the trie
    trie->min_child_hits = 0;
    numtrie_t* curr = trie;
    for (int i = 0;i<depth; i++){
        if ((sequence[i] > '9') || (sequence[i] < '0')){ //check to make sure sequence is a number
            printf("Invalid sequence. Char %c is not a number\n",sequence[i]);
            exit(1);
        }
        code = sequence[i] - '0';
        if (curr->children[code] == NULL){
            curr->children[code] = init_numtrie_helper(curr);
        }
        curr = curr->children[code];
        curr->elements++;
        curr->min_child_hits = 0;
    }
    if (curr->has_entry){
        printf("Element accessed by sequence %s already present in trie. Cannot overwrite\n",sequence);
        exit(1);
    }
    curr->has_entry = true;
    curr->data = data;
    return 0;
}

/*Helper function that updates the elements and minimum child at a node. This is 
comparmenetalized into its own funciton so that it can be looped into other update
functions*/


static bool update_min_ele_at_node(numtrie_t* curr){
    int local_min = (curr->has_entry) ? curr->my_hits : INT_MAX;
    int local_elements = (curr->has_entry) ? 1 : 0;
    //printf("-*-update min ele asked to update %p\n",curr);
    for (int x = 0;x<10;x++){
        if (curr->children[x] == NULL){
            continue;
        }
        //printf("--update min ele examining %p mch %d with local min at %d\n",curr->children[x],curr->children[x]->min_child_hits,local_min);
        if (curr->children[x]->elements == 0){
            free_trie(curr->children[x]);
            curr->children[x] = NULL;
            //printf("child %p\n",curr->children[x]);
            continue;
            
        }
        if (curr->children[x]->min_child_hits < local_min){
            local_min = curr->children[x]->min_child_hits;
        }
        local_elements = local_elements + curr->children[x]->elements;
    }
    curr->elements = local_elements;
    curr->min_child_hits = local_min; //adjust the local min
    //printf("-*-found  %p to have %d elements and %d local min\n",curr,curr->elements,curr->min_child_hits);
    return false;
}


/*A flexibile delete helper, that assumes that we're starting somewhere in the tree, and want to
Work upwards, deleting and updating as we go. This allows the act of deletion and updating to happen
After any style of locating a node; either by random selection, or by minimum, or by name
*/
static void *delete_data_helper(numtrie_t* trie,int depth){
    trie->has_entry = false; 
    void* data = trie->data;
    
    for (int i = 0;i<=MAXDEPTH;i++){
        //printf("--delete_data_helper examining %p\n",trie);
        update_min_ele_at_node(trie);
        //printf("Elements after update %d\n",trie->elements);
        if (trie->parent == NULL){
            break;
        }
        trie = trie->parent;
    }
    return data; 
}

/*The had part about tries is removing data in them. Worst part of Tries is the ammount of data required for them. The worst case scenario is that
We have a long branch of the tree that was used to store, and then a single node at the end of that is removed. Without removing the long tree, we have
Incredible space spendings at no apperent benefit. To facilitate this, we have a cleanup function that checks if such data is usefull anymore.*/
void* delete_data(numtrie_t* trie,char* sequence){
    //first, we never want to remove the head of the trie
    int depth = strlen(sequence);
    int code;
    /* If we don't NULL out array entries where we've freed the trees, we'll run into issues. 
    We could solve this by adding in a parent pointer, but at present, that's not necessary. All we need to do is keep
    Track of the parent, and appropriate index number so that we can set freed entries to NULL*/
    numtrie_t* curr = trie;
    //printf("--head at %p\n",trie);
    for (int i = 0;i<depth; i++){
        if ((sequence[i] > '9') || (sequence[i] < '0')){ //check to make sure sequence is a number
            printf("Invalid sequence. Char %c is not a number\n",sequence[i]);
            exit(1);
        }
        code = sequence[i] - '0';
        if (curr->children[code] == NULL){
            printf("message with sequence code %s not found\n",sequence);
            return NULL;
        }
        curr = curr->children[code];
        //printf("--child at %p\n",curr);
    }
    // printf("--last useful at %p\n",last_usefull);
    
    return delete_data_helper(curr,depth);
}




/*Deletes the node with the fewest hits in the trie*/
void* delete_min(numtrie_t* trie){
    if (trie->elements == 0){
        printf("Cannot delete min from empty tree\n");
        return NULL;
    }
    for (int i = 0;i<MAXDEPTH;i++){
        for (int x = 0;x<10;x++){
            if (trie->children[x] == NULL){
                continue;
            }
            //printf("--delete min examining node %p with %d ele and %d hits and %d minhits\n",trie,trie->elements,trie->my_hits,trie->min_child_hits);
            
            if ((trie->children[x]->has_entry) && (trie->min_child_hits == trie->children[x]->my_hits)){
                //printf("--returning %p at depth %d with %d hits \n",trie->children[x],i,trie->children[x]->my_hits);
                return delete_data_helper(trie->children[x],i);
            }
            if (trie->min_child_hits == trie->children[x]->min_child_hits){
                trie = trie->children[x];
            } 
        }
    }
    printf("Find_min_error. An invalid controll path has been reached");
    exit(1);
}


/*void* delete_random(numtrie_t* trie){
    int deletion = rand_range(1,trie->elements);
    int current_sum = 0;
    for (int i = 0;i<MAXDEPTH;i++){
        for (int x = 0;x<10;x++){
            if (current_sum + trie->children[x]->elements < deletion){
                current_sum = current_sum + trie->children[x]->elements;
                continue;
            }
            if (deletion != current_sum + 1){
                trie = trie->children[x];
                continue;
            }
            return delete_data_helper(trie->children[x],i);
        }
    }
    printf("delete_random error. An invalid controll path has been reached");
    exit(1);
}*/

void* delete_random(numtrie_t* trie) {
    int deletion = rand_range(1, trie->elements);
    int current_sum = 0;
    for (int i = 0; i < MAXDEPTH; i++) {
        for (int x = 0; x < 10; x++) {
            // NAT: Check if the child exists before accessing its elements
            if (trie->children[x] == NULL) {
                continue;
            }

            if (current_sum + trie->children[x]->elements < deletion) {
                current_sum = current_sum + trie->children[x]->elements;
                continue;
            }

            // NAT: Move down the trie if deletion does not match
            if ((deletion == current_sum + 1) && trie->children[x]->has_entry) {
                // NAT: Delete the data at the specified location
                return delete_data_helper(trie->children[x], i);
                
            }
            trie = trie->children[x];
            
           
        }
    }
    printf("delete_random error. An invalid control path has been reached");
    exit(1);
}


/*searches the trie for an entry with a given sequence. If no entry if found, the function returns NULL*/
void* search(numtrie_t* trie,char* sequence){
    int depth = strlen(sequence);
    if (depth > MAXDEPTH){
        printf("Sequence code %s is greater than max depth of MAXDEPTH\n",sequence);
        return NULL;
    }
    int code;
    numtrie_t* curr = trie;
    for (int i = 0;i<depth; i++){
        if ((sequence[i] > '9') || (sequence[i] < '0')){ //check to make sure sequence is a number
            printf("Invalid sequence. Char %c is not a number\n",sequence[i]);
            return NULL;
        }
        code = sequence[i] - '0';
        if (curr->children[code] == NULL){
            //printf("Item not found\n");
            return NULL;
        }
        curr = curr->children[code];
    }
    if (!curr->has_entry){
        //printf("Element accessed by sequence %s exists but no data is stored there\n",sequence);
        return NULL;
    }
    //update the min_hit tree
    curr->my_hits++;
    void* return_data = curr->data;
    for (int i = 0;i<=MAXDEPTH;i++){ //reupdate min element
        update_min_ele_at_node(curr);
        if (curr->parent == NULL){
            break;
        }
        curr = curr->parent;
    }

    return return_data;
}

