OBJS = src/main.o src/queue.o src/io.o src/fileio.o src/sort.o
CFLAGS = -Iinclude

lab4: $(OBJS)
	gcc $(OBJS) -o lab4

src/main.o: src/main.c
	gcc $(CFLAGS) -c src/main.c -o src/main.o

src/queue.o: src/queue.c
	gcc $(CFLAGS) -c src/queue.c -o src/queue.o

src/io.o: src/io.c
	gcc $(CFLAGS) -c src/io.c -o src/io.o

src/fileio.o: src/fileio.c
	gcc $(CFLAGS) -c src/fileio.c -o src/fileio.o

src/sort.o: src/sort.c
	gcc $(CFLAGS) -c src/sort.c -o src/sort.o

