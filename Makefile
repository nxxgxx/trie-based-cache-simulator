MAIN = temp_numtrie.o temp_genrand.o

numtrie: numtrie.c numtrie.h genrand
	gcc -Wall -c numtrie.c -o temp_numtrie.o

test_numtrie: numtrie trie_test.c 
	gcc -Wall -c trie_test.c -o temp_trie_test.o 
	gcc temp_trie_test.o $(MAIN) -o trie_test.o

genrand: genrand.h genrand.c 
	gcc -Wall -c genrand.c -o temp_genrand.o

message: message.c message.h
	gcc -Wall -c message.c -o temp_message.o

main: numtrie message genrand message_bot main.c
	gcc -c -Wall main.c -o temp_main.o
	gcc -Wall -o main.o temp_main.o temp_numtrie.o temp_message.o temp_genrand.o temp_message_bots.o

test_message: test_message.c message
	gcc -c -Wall test_message.c -o temp_test_message.o 
	gcc -Wall temp_test_message.o temp_message.o -o test_message.o

message_bot: message_bots.c message_bots.h
	gcc -Wall -c message_bots.c -o temp_message_bots.o

cache_test: cache_test.c numtrie message message_bot
	gcc -Wall -c cache_test.c -o temp_cache_test.o
	gcc temp_cache_test.o temp_numtrie.o temp_message.o temp_message_bots.o temp_genrand.o -o cache_test

clean:
	rm -f temp_numtrie.o 
	rm -f temp_trie_test.o
	rm -f temp_message.o
	rm -f temp_test_message.o
	rm -f temp_cache_test.o
	rm -f cache_test
	rm -f temp_message_bots.o
	rm -f temp_genrand.o
	rm -f main.o
	rm -f temp_main.o
	rm -f temp_message.o
	rm -f trie_test.o
	rm -f test_message.o

test: main #test_message
	./main.o

ntest: cache_test
	./cache_test random

leaks: test
	leaks -atExit -- ./trie_test.o