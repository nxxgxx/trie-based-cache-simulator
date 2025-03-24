#include "numtrie.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct tester {
    int num;
}tester_t;

tester_t* init_tester(int num){
    tester_t* ret = (tester_t*)malloc(sizeof(tester_t));
    ret->num = num;
    return ret;
}

void test_search(int test_number,numtrie_t *trie,char* sequence,int expected_result){
    tester_t* test = search(trie,sequence);
    if (test->num == expected_result){
        printf("test %d passed\n",test_number);
    } else {
        printf("search test %d failed. Expected %d but recieved %d\n",test_number,expected_result,test->num);
    }
}

void test_search_fail(int test_number,numtrie_t *trie,char* sequence){
    if (search(trie,sequence) == NULL){
        printf("test %d passed\n",test_number);
    } else {
        printf("search test %d failed. Expected NULL result\n",test_number);
    }
}

void test_elements(int test_number,numtrie_t *trie,int expected_elements){
    if (trie->elements == expected_elements){
        printf("test %d passed\n",test_number);
    } else {
        printf("elements test %d failed. Expected %d elements but found %d\n",test_number,expected_elements,trie->elements);
    }
}

void test_min(int test_number,numtrie_t *trie,int expected_elements){
    if (trie->min_child_hits == expected_elements){
        printf("test %d passed\n",test_number);
    } else {
        printf("min test %d failed. Expected %d elements but found %d\n",test_number,expected_elements,trie->min_child_hits);
    }
}

void min_delete_test(int test_number, numtrie_t* trie,int expected_elements){
    tester_t* r = (tester_t*)delete_min(trie);
    if (r->num == expected_elements){
        printf("test %d passed\n",test_number);
    } else {
        printf("min delete test %d failed. Expected %d elements but found %d\n",test_number,expected_elements,r->num);
    }
}

void test_search_functionality(){
    numtrie_t* trie = init_numtrie();
    int t_num = 1;
    tester_t* m1 = init_tester(1);
    tester_t* m2 = init_tester(2);
    tester_t* m3 = init_tester(3);
    

    add_node(trie,(void*)m1,"12");
    add_node(trie,(void*)m2,"13");
    add_node(trie,(void*)m3,"2");

    test_search(t_num++,trie,"12",1);
    test_search(t_num++,trie,"13",2);
    test_search(t_num++,trie,"2",3);
    test_search_fail(t_num++,trie,"56");

    free(m1);
    free(m2);
    free(m3);
    free_trie(trie);
    printf("--Search tests complete--\n");
}

void test_min_hit(){
    printf("--Min hits tests start\n");
    numtrie_t* trie = init_numtrie();
    int t_num = 1;
    tester_t* m1 = init_tester(1);
    tester_t* m2 = init_tester(2);
    tester_t* m3 = init_tester(3);
    

    add_node(trie,(void*)m1,"12");
    add_node(trie,(void*)m2,"13");
    add_node(trie,(void*)m3,"2");
    
    search(trie,"12");
    search(trie,"12");
    search(trie,"12");
    
    //printf("debug node #1 hits %d\n",trie->children[1]->min_child_hits);
    test_min(t_num++,trie,0);
    //printf("debug node #12 hits %d\n",trie->children[1]->children[2]->my_hits);
    search(trie,"13");
    search(trie,"2");
    // printf("--debug node #2 hits %d\n",trie->children[2]->my_hits);
    // printf("--debug node #1 mch %d\n",trie->children[1]->min_child_hits);
    // printf("--debug node #2 mch %d\n",trie->children[2]->min_child_hits);
    // printf("--debug node #12 hits %d\n",trie->children[1]->children[2]->my_hits);
    // printf("--debug node #13 hits %d\n",trie->children[1]->children[3]->my_hits);
    // printf("--debug root mch %d\n",trie->min_child_hits);
    test_min(t_num++,trie,1);
    test_min(t_num++,trie->children[1],1);
    test_min(t_num++,trie->children[1]->children[2],3);
    search(trie,"13");
    search(trie,"2");
    test_min(t_num++,trie,2);
    add_node(trie,(void*)m3,"22");
    test_min(t_num++,trie,0);

    free(m1);
    free(m2);
    free(m3);
    free_trie(trie);
    printf("--min_hits tests complete--\n");
}

void test_delete_functionality(){
    printf("--delete tests begin\n");
    numtrie_t* trie = init_numtrie();
    int t_num = 1;
    tester_t* m1 = init_tester(1);
    tester_t* m2 = init_tester(2);
    tester_t* m3 = init_tester(3);
    

    add_node(trie,(void*)m1,"12");
    add_node(trie,(void*)m2,"13");
    add_node(trie,(void*)m3,"123");
    delete_data(trie,"12");
    test_search(t_num++,trie,"123",3);
    test_search_fail(t_num++,trie,"12");

    free(m1);
    free(m2);
    free(m3);
    free_trie(trie);
    printf("--delete tests complete--\n");
}

void test_element_count(){
    printf("--Element count tests begin\n");
    numtrie_t* trie = init_numtrie();
    int t_num = 1;
    tester_t* m1 = init_tester(1);
    tester_t* m2 = init_tester(2);
    tester_t* m3 = init_tester(3);
    

    add_node(trie,(void*)m1,"12");
    add_node(trie,(void*)m2,"13");
    add_node(trie,(void*)m3,"2");
    

    test_elements(t_num++,trie,3); //1
    test_elements(t_num++,trie->children[1],2);
    delete_data(trie,"12");
    delete_data(trie,"2");
    test_elements(t_num++,trie->children[1],1); //3
    test_elements(t_num++,trie,1); //4

    free(m1);
    free(m2);
    free(m3);
    free_trie(trie);
    printf("--Element count tests complete--\n");
}

void test_min_delete(){
    //printf("--min delete tests begin\n");
    numtrie_t* trie = init_numtrie();
    int t_num = 1;
    tester_t* m1 = init_tester(1);
    tester_t* m2 = init_tester(2);
    tester_t* m3 = init_tester(3);
    

    add_node(trie,(void*)m1,"12");
    add_node(trie,(void*)m2,"13");
    add_node(trie,(void*)m3,"2");
    
    search(trie,"2");
    search(trie,"2");
    search(trie,"2");
    search(trie,"13");

    // printf("12 at--%p mch %d\n",trie->children[1]->children[2],trie->children[1]->children[2]->min_child_hits);;
    // printf("2 at--%p mch %d\n",trie->children[2],trie->children[2]->min_child_hits);
    // printf("1 at--%p mch %d\n",trie->children[1],trie->children[1]->min_child_hits);
    // printf("13 at--%p mch %d\n",trie->children[1]->children[3],trie->children[1]->children[3]->min_child_hits);
    // printf("root at--%p mch %d\n",trie,trie->min_child_hits);
    min_delete_test(t_num++,trie,1);
    min_delete_test(t_num++,trie,2);
    min_delete_test(t_num++,trie,3);

    free(m1);
    free(m2);
    free(m3);
    free_trie(trie);
    printf("--min delete tests complete--\n");
}




int main(int argc, char** args){
    // test_search_functionality();
    // test_delete_functionality();
    // test_element_count();
    //test_min_hit();
    test_min_delete();
    return 0;
}