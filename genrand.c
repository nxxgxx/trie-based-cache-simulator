#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/*Utility functions*/

static long long power(int base, int power);




/*code for generating a random number*/

/*This is a struct that takes all the parameters for a given lcg
x_0 - the start value or 'seed'
m - the modulus 
a - the first multiplier
c - the addative multiplier*/
typedef struct seed{
    long long x_0,m,a,c;
}seed_t;




/*This is an LCG that takes a seed struct for its parameters. It will generate a pseudo-random number between 0 and the seed value of m*/
static long long random_number_gen_unseeded(seed_t* seed){
    long long ret = (((seed->a * seed->x_0) + seed->c) % seed->m);
    seed->x_0 = ret;
    return ret;
}

long long random_number_gen(){
    seed_t seed;
    seed.x_0;
    seed.a = 1664525; // These testvalues were borrowed from wikipedia
    seed.c = 1013904223; 
    seed.m = power(2,32);
    long long ret = (((seed.a * seed.x_0) + seed.c) % seed.m);
    seed.x_0 = ret;
    return ret;
}


/*randrange*/

/*uses the above code for generating a random number and uses it to generate a random number within a range of numbers
parameters:
start - long long to start the range at inclusive
end - long long to end the range at inclusive
seed - struct which contains all the paramaeters for an LCG

returns a long long result
*/


static long long rand_range_unseeded(long long start,long long end,seed_t* seed){
    if (seed->m < start - end){
        printf("Ranged exceeds seed parameters. Please use a different seed and try again");
        exit(1);
    }
    long long ret = random_number_gen(seed) % ((end - start) + 1);
    return start + ret;
}

/*returns a number in the range of start[inclusive], end[exclusive]*/
long long rand_range(long long start,long long end){
    long long ret = llabs(random_number_gen() % ((end - start) + 1));
    return start + ret;
}


/*Returns an allocated random string of length provided as a parameter*/
void random_string(int length,char* buff){
    if (length == 0){
        printf("Cannot create string of length 0\n");
        exit(1);
    }
    char* r_string = (char*)malloc(sizeof(char)*length);
    int num;
    for (int i = 0;i<(length -1);i++){
        buff[i] = ('a' + rand_range(0,25));
    }
    buff[length-1] = '\0';
}



/*Helper function that returns the power of something*/
static long long power(int base, int power){
    long long res = base;
    for (int i = 0;i< power -1;i++){
        res = res * base;
    }

    return res;
}
