all: lab3

lab3: main.o
	clang -Wall -Wextra -std=c17 main.o -o lab3

main.o: main.c
	clang -Wall -Wextra -std=c17 -c main.c

clean:
	rm -f *.o lab3
