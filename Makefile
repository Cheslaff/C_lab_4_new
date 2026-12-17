CFLAGS = -Iinclude -O2

OBJS = src/main.o src/queue.o src/io.o src/fileio.o src/sort.o
BENCH_OBJS = src/bench.o src/queue.o src/io.o src/sort.o

lab4: $(OBJS)
	gcc $^ -o $@

bench: $(BENCH_OBJS)
	gcc $^ -o $@

src/%.o: src/%.c
	gcc $(CFLAGS) -c $< -o $@

bench_run: bench
	@mkdir -p results
	python3 bench.py

.PHONY: bench_run