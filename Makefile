# Made by <redacted> (unboundcelestial) on 5/14/26. Makefile for bubsort program, which implements the bubble sort algorithm.
bubsort: main.o bubsort.o
	gcc main.o bubsort.o -o bubsort

main.o: main.c bubsort.h
	gcc -c main.c

bubsort.o: bubsort.c bubsort.h
	gcc -c bubsort.c

clean:
	rm -f *.o bubsort
