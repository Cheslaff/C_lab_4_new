#ifndef QUEUE_H
#define QUEUE_H

// статус коды
typedef enum{
    ok, // 0
    error // 1
} Status;

// структурки
typedef struct Node{
    double value;
    struct Node *next;
} Node;

typedef struct{
    Node *start;
    Node *end;
    unsigned int size;
} Queue;

// функции
void queue_init(Queue *q);
Status queue_push(Queue *q, double val);
Status queue_pop(Queue *q, double *val);
void queue_clear(Queue *q);

#endif