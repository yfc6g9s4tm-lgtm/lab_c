CC = gcc
CFLAGS = -Wall -Wextra -std=c11

OBJ = main.o stack.o sort.o fileio.o benchmark.o

all: lab

lab: $(OBJ)
	$(CC) $(CFLAGS) -o lab $(OBJ)

main.o: main.c stack.h sort.h fileio.h benchmark.h
	$(CC) $(CFLAGS) -c main.c

stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c

sort.o: sort.c sort.h
	$(CC) $(CFLAGS) -c sort.c

fileio.o: fileio.c fileio.h
	$(CC) $(CFLAGS) -c fileio.c

benchmark.o: benchmark.c benchmark.h sort.h fileio.h
	$(CC) $(CFLAGS) -c benchmark.c

bench: lab
	./lab --bench

plot:
	gnuplot plot.gp

clean:
	rm -f *.o lab input.txt sorted.txt *.sorted test_*.txt benchmark.csv benchmark.png

.PHONY: all bench plot clean
