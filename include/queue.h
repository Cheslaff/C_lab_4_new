#ifndef QUEUE_H
#define QUEUE_H

#include "status.h"

// структурки
typedef struct Node{
    double value;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct{
    Node *start;
    Node *end;
    unsigned int size;
} Queue;

// функции
void queue_init(Queue *q);
Status queue_push(Queue *q, double val);
void append_node(Queue *q, Node *node);
Status queue_pop(Queue *q, double *val);
void queue_clear(Queue *q);

void concat(Queue *a, Queue *b);

#endif