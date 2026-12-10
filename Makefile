all: lab3

lab3: main.o deque.o sort.o
	clang -Wall -Wextra -std=c17 main.o deque.o sort.o -o lab3

main.o: main.c
	clang -Wall -Wextra -std=c17 -c main.c

deque.o: deque.c deque.h
	clang -Wall -Wextra -std=c17 -c deque.c

sort.o: sort.c sort.h deque.h
	clang -Wall -Wextra -std=c17 -c sort.c

clean:
	rm -f *.o lab3