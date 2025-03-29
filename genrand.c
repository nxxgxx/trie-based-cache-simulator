#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h> // NAT ADDED for seeding

/*Utility functions*/
static long long power(int base, int power);

/*code for generating a random number*/

/*This is a struct that takes all the parameters for a given lcg
x_0 - the start value or 'seed'
m - the modulus 
a - the first multiplier
c - the additive multiplier*/
typedef struct seed{
    long long x_0, m, a, c;
} seed_t;

// NAT ADDED - global seed variable
static seed_t global_seed;

// NAT ADDED - Initializes the global seed with a random starting value
void initialize_random_seed() {
    srand(time(NULL));  // Seed the standard random number generator once
    global_seed.x_0 = rand();  // Use rand() to get an initial seed value
    global_seed.a = 1664525;
    global_seed.c = 1013904223;
    global_seed.m = power(2, 32);
    printf("[INIT] Seed initialized with x_0 = %lld\n", global_seed.x_0);
}

// NAT ADDED - Generates a pseudo-random number using the global seed
long long random_number_gen() {
    if (global_seed.x_0 == 0) {
        initialize_random_seed();  // Initialize if not already done
    }
    long long ret = (((global_seed.a * global_seed.x_0) + global_seed.c) % global_seed.m);
    global_seed.x_0 = ret;
    return ret;
}

// NAT ADDED - Generates a random number within a specified range [start, end]
long long rand_range(long long start, long long end) {
    long long ret = llabs(random_number_gen() % ((end - start) + 1));
    return start + ret;
}

/*This is an LCG that takes a seed struct for its parameters. It will generate a pseudo-random number between 0 and the seed value of m*/
static long long random_number_gen_unseeded(seed_t* seed){
    long long ret = (((seed->a * seed->x_0) + seed->c) % seed->m);
    seed->x_0 = ret;
    return ret;
}

/*randrange*/

/*Uses the above code for generating a random number and uses it to generate a random number within a range of numbers
parameters:
start - long long to start the range at inclusive
end - long long to end the range at inclusive
seed - struct which contains all the parameters for an LCG

returns a long long result
*/
static long long rand_range_unseeded(long long start, long long end, seed_t* seed) {
    if (seed->m < start - end) {
        printf("Range exceeds seed parameters. Please use a different seed and try again");
        exit(1);
    }
    long long ret = random_number_gen() % ((end - start) + 1);
    return start + ret;
}

/*Returns an allocated random string of length provided as a parameter*/
void random_string(int length, char* buff) {
    if (length == 0) {
        printf("Cannot create string of length 0\n");
        exit(1);
    }
    // char* r_string = (char*)malloc(sizeof(char) * length); - nat comment out to see if it clears warning.
    // int num; - nat comment out to see if it clears warning.
    for (int i = 0; i < (length - 1); i++) {
        buff[i] = ('a' + rand_range(0, 25));
    }
    buff[length - 1] = '\0';
}

/*Helper function that returns the power of something*/
static long long power(int base, int power) {
    long long res = base;
    for (int i = 0; i < power - 1; i++) {
        res = res * base;
    }

    return res;
}
