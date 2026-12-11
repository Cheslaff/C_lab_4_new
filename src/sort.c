#include <stddef.h>
#include "sort.h"


void select_sort(Queue *q){
    Queue res;
    queue_init(&res);

    while (q->start != NULL){
        Node **min_link = &q->start;
        for (Node **link = &q->start->next; *link != NULL; link = &(*link)->next){
            if ((*link)->value < (*min_link)->value){
                min_link = link;
            }
        }
        Node *min = *min_link;  // указатель min на ноду
        *min_link = min->next;  // перескакиваем эту ноду (исключаем из списка)
        append_node(&res, min);
    }
    *q = res;
}