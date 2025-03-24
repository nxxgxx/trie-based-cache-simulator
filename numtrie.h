#ifndef numtrie_h
#define numtrie_h

#include <stdbool.h>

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

numtrie_t* init_numtrie();
void free_trie(numtrie_t* trie);
int add_node(numtrie_t* trie,void* data,char* sequence);
void* delete_data(numtrie_t* trie,char* sequence);
void* search(numtrie_t* trie,char* sequence);
void* delete_min(numtrie_t* trie);
void* delete_random(numtrie_t* trie);



#endif