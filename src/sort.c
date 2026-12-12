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


void swap_nodes(Queue *q, Node *a, Node *b) {
    if (a == b) return;

    if (b->next == a) {
        swap_nodes(q, b, a);
        return;
    }

    if (a->next == b) {
        Node *ap = a->prev;
        Node *bn = b->next;

        if (ap){
            ap->next = b;
        }
        else q->start = b;

        if (bn) bn->prev = a;
        else q->end = a;

        b->prev = ap;
        b->next = a;
        a->prev = b;
        a->next = bn;

        return;
    }

    Node *ap = a->prev;
    Node *an = a->next;
    Node *bp = b->prev;
    Node *bn = b->next;

    if (ap) ap->next = b;
    else q->start = b;

    if (an) an->prev = b;

    if (bp) bp->next = a;
    else q->start = a;

    if (bn) bn->prev = a;

    a->prev = bp;
    a->next = bn;
    b->prev = ap;
    b->next = an;

    if (q->end == a) q->end = b;
    else if (q->end == b) q->end = a;
}


Node *middle_node(Node *low, Node *high) {
    Node *slow = low;
    Node *fast = low;

    while (fast != high && fast->next != high) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}


Node *hoare_partition(Queue *q, Node **low, Node **high) {
    double pivot = middle_node(*low, *high)->value;

    Node *i = *low;
    Node *j = *high;

    while (1) {
        while (i->value < pivot) i = i->next;
        while (j->value > pivot) j = j->prev;

        if (i == j || i->prev == j)
            return j;

        Node *left = i;
        Node *right = j;

        swap_nodes(q, left, right);

        if (*low == left) *low = right;
        else if (*low == right) *low = left;

        if (*high == left) *high = right;
        else if (*high == right) *high = left;

        i = right->next;
        j = left->prev;
    }
}

void quick_sort_range(Queue *q, Node *low, Node *high) {
    if (low == NULL || high == NULL || low == high)
        return;

    Node *split = hoare_partition(q, &low, &high);

    if (low != split)
        quick_sort_range(q, low, split);

    if (split != high)
        quick_sort_range(q, split->next, high);
}

void quick_sort(Queue *q) {
    if (q->size < 2) return;

    quick_sort_range(q, q->start, q->end);
}