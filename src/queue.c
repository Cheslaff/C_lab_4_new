#include <stdio.h>
#include <stdlib.h>
#include "queue.h"


void queue_init(Queue *q){
    q->size = 0;
    q->start = NULL;
    q->end = NULL;
}

Status queue_push(Queue *q, double val){
    Node *node = malloc(sizeof(*node));  // выделили память под ноду
    if (node == NULL){
        return error;
    }

    node->value = val;
    node->next = NULL;
    node->prev = q->end;

    if (q->end == NULL){
        q->start = node;
    }
    else{
        q->end->next = node;
    }

    q->size = q->size + 1;
    q->end = node;
    return ok;
}

void append_node(Queue *q, Node *node){
    node->next = NULL;
    node->prev = q->end;

    if (q->end == NULL){
        q->start = node;
    }
    else{
        q->end->next = node;
    }
    q->end = node;
    q->size++;
}

Status queue_pop(Queue *q, double *val){
    Node *node = q->start;
    if (node == NULL){
        return error;
    }
    *val = node->value;
    q->start = node->next;
    if (q->start == NULL){
        q->end = NULL;
    }
    else{
        q->start->prev = NULL;
    }
    free(node); // т.к нода удалена, то чистим память
    q->size = q->size - 1;
    return ok;
}


void concat(Queue *a, Queue *b){
    if (b->start == NULL){
        return;
    }
    if (a->end == NULL){
        a->start = b->start;
        b->start->prev = NULL;
    }
    else{
        a->end->next = b->start;
        b->start->prev = a->end;
    }
    a->end = b->end;
    a->size += b->size;
    queue_init(b);
}


void queue_clear(Queue *q){
    double dummy;
    while (queue_pop(q, &dummy) == ok){};
}