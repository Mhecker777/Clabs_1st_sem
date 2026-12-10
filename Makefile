all: lab3

lab3: main.o deque.o sort.o file_io.o
	clang -Wall -Wextra -std=c17 main.o deque.o sort.o file_io.o -o lab3

main.o: main.c deque.h sort.h file_io.h
	clang -Wall -Wextra -std=c17 -c main.c

deque.o: deque.c deque.h
	clang -Wall -Wextra -std=c17 -c deque.c

sort.o: sort.c sort.h deque.h
	clang -Wall -Wextra -std=c17 -c sort.c

file_io.o: file_io.c file_io.h deque.h
	clang -Wall -Wextra -std=c17 -c file_io.c

clean:
	rm -f *.o lab3