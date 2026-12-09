OBJS = src/queue.o
CFLAGS = -Iinclude

lab4: $(OBJS)
	gcc $(OBJS) -o lab4

src/queue.o: src/queue.c
	gcc $(CFLAGS) -c src/queue.c -o src/queue.o
