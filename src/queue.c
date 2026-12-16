#include <stdlib.h>
#include "queue.h"


int queue_push(Queue *q, double val){
    Node *node = (Node *)malloc(sizeof(Node));  // выделили память под ноду
    if (node == NULL){
        return 1;
    }

    node->value = val;
    node->next = NULL;

    if (q->end == NULL){
        q->start = node;
    }
    else{
        q->end->next = node;
    }

    q->end = node;
    return 0;
}


int queue_pop(Queue *q, double *val){
    Node *node = q->start;
    if (node == NULL){
        return 1;
    }
    *val = node->value;
    q->start = node->next;
    if (q->start == NULL){
        q->end = NULL;
    }
    free(node); // т.к нода удалена, то чистим память
    return 0;
}
