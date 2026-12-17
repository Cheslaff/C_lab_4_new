#include <stdio.h>
#include <time.h>
#include "io.h"
#include "queue.h"
#include "sort.h"

char line[LINE_SIZE];

double now(void){
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

void clear(Queue *q){
    double v;
    while (queue_pop(q, &v) == 0){}
}

int main(void){
    read_line(stdin, line, sizeof(line));

    Queue q1 = {NULL, NULL};
    Queue q2 = {NULL, NULL};
    parse_numbers(line, &q1);
    parse_numbers(line, &q2);

    double t0 = now();
    select_sort(&q1);
    double t1 = now();
    quick_sort(&q2);
    double t2 = now();

    printf("%.6f %.6f\n", t1 - t0, t2 - t1);
    clear(&q1);
    clear(&q2);
    return 0;
}