# Integration

Initially, we worked in parallel, and the first step towards integration was to modify `cache_test.c`. The original build, for functionality and independence, was constructed using an array-based caching approach. The steps towards integration were as follows:

1. Replaced the array structure 
    - replaced with the Trie using `numtrie_t`
    - this utilizes the Trie functions for insertion (`add_node()`), lookup (`search()`), and deletion (`delete_min()`, `delete_random()`).

2. Unified the Cache initializaion.
    - this was done by using `init_numtrie()`
    - the caching policy is set based on command line args.
        - the these command line args are great for testing specific cachine strategies such as `./cache_test random` or `./cache_test lru`

3. Lookup and Insertion.
    - with the integration, lookup is handled through the Trie `search()` function
    - Insertion now uses `add_node()`
        - Random uses `delete_random()`
        - LRU uses `delete_min()`

These changes now allow for a more realistic simulation with message accessing patterns rolled out with message bots to generate realistic message IDs. The approach is to track cache hits and misses while maintaining a clean output. To ensure efficient cache management, the system checks whether the cache is full before applying a replacement policy. The simulation leverages message bots to generate realistic message access patterns, creating short-term, medium-term, and long-term message IDs that mimic real-world scenarios. The output is designed to be clean and easy to read, providing structured printouts of cache hits, misses, and hit ratios for straightforward analysis.

---

## WIP for nat:

I am struggling with storing and retrieveing messages from disk... adding non-intrusive debugging statements in message.c

FOR STORING:
I am trying to verify the path and if it opens correctly
check if the file exists after storing and print the contents of the file.

FOR RETRIEVING:
I am trying to verify the path and if it opens correctly
and if it does, I want it to pring each line read from the file (verifying data)

---
Here is a my current output:

➜  CS5600-PJ1 git:(main) ✗ ./cache_test random
[INIT] Medium-term message ID: 590 with access count: 8
[INIT] Medium-term message ID: 462 with access count: 4
[INIT] Medium-term message ID: 598 with access count: 3
[INIT] Medium-term message ID: 495 with access count: 6
[INIT] Medium-term message ID: 371 with access count: 4
[INIT] Long-term message ID: 969 with access count: 13
[INIT] Long-term message ID: 997 with access count: 11
[INIT] Long-term message ID: 821 with access count: 17
[INIT] Long-term message ID: 852 with access count: 15
[INIT] Long-term message ID: 860 with access count: 17
Using RANDOM caching strategy
[INIT] Created messages directory
[ACCESS] Attempting to access message 0000000969
[MISS] Message 0000000969 not found in cache, attempting retrieval
[DEBUG] Retrieving from path: ./messages/0000000969
[DEBUG] Attempting to open file at path: ./messages/0000000969
[ERROR] Failed to retrieve message: No such file or directory
[DEBUG] Path tried: ./messages/0000000969
➜  CS5600-PJ1 git:(main) ✗ 

---

the file does not exist when fopen is called!

[DEBUG] Retrieving from path: ./messages/0000000169
[DEBUG] Attempting to open file at path: ./messages/0000000169
[ERROR] Failed to retrieve message: No such file or directory
[DEBUG] Path tried: ./messages/0000000169

messages are not being created `store_msg()`

---

# JEN... after a lot of debugging and back and forth here is what I've got:

when I run the program
- make
- make cache_test
- ./cache_test lru
- ./cache_test random

we are now generating a messages file that looks like this:

```
identifier: 000000
time_sent: 1743137088
sender: sender
reciever: receiv
recieved: 0
message: This is a test message
```

I am too tired to keep on keeping on right now(bed time). I have a local file with your original `message.c` from before I started making any edits and adding debugging statements.

---

# Friday March 28th: rand() function in get_weighted_id:

we were only generating 2 numbers:
    - the random number generator was not initialized right
    - the seed value x_0 was not set or updating, so the output was always the same.

I added the `srand(time(NULL))` function to seed the random number generator at the start
I added a seed initialization function `(initialize_random_seed())` for seeding before any random number gen
Implemented a global seed variable for consistency

I addd a test file `test_genrand.c`
 - compile with: gcc -Wall test_genrand.c genrand.c -o test_genrand
 - test with: ./test_genrand

sample output:

```
➜  CS5600-PJ1 git:(main) ✗ ./test_genrand
[INIT] Seed initialized with x_0 = 79545697
Random number (1-100): 61
Random number (0-50): 50
Random number (0-1000): 215
Random string of length 10: xezktuvqx
➜  CS5600-PJ1 git:(main) ✗ ./test_genrand
[INIT] Seed initialized with x_0 = 81999519
Random number (1-100): 15
Random number (0-50): 9
Random number (0-1000): 237
Random string of length 10: vqnidolyl
➜  CS5600-PJ1 git:(main) ✗ ./test_genrand
[INIT] Seed initialized with x_0 = 82033133
Random number (1-100): 17
Random number (0-50): 37
Random number (0-1000): 979
Random string of length 10: zarwrmrqt
➜  CS5600-PJ1 git:(main) ✗ 
```

the numbers are within range and the string is the right length with random  numbers and letters generating every time.