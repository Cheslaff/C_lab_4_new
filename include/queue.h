#ifndef QUEUE_H
#define QUEUE_H


// структурки
typedef struct Node{
    double value;
    struct Node *next;
} Node;

typedef struct{
    Node *start;
    Node *end;
} Queue;


// функции
// void queue_init(Queue *q);
int queue_push(Queue *q, double val);
int queue_pop(Queue *q, double *val);
// void append_node(Queue *q, Node *node);
// void queue_clear(Queue *q);
// Status queue_copy(Queue *a, Queue *b);

#endif