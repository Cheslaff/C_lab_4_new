#include <stddef.h>
#include "sort.h"


void select_sort(Queue *q){
    Queue res = {NULL, NULL};
    Queue rest = {NULL, NULL};
    double val;
    unsigned int n_sorted, rem, i;
    double min;
    int have_min;
    unsigned int count = 0;

    // пересчёт кол-ва элементов
    while (queue_pop(q, &val) == 0){
        queue_push(&rest, val);
        count++;
    }

    while (queue_pop(&rest, &val) == 0){
        queue_push(q, val);
    }

    for (n_sorted = 0; n_sorted < count; n_sorted++){
        rem = count - n_sorted;
        min = 0.0;
        have_min = 0;  // есть ли кандидат на мин. значение

        // сохраняем минималку, остальных в rest
        for (i = 0; i < rem; i++){
            if (queue_pop(q, &val) != 0){
                break;
            }

            if (!have_min || val < min){
                if (have_min){
                    queue_push(&rest, min);  // прошлой минимум в rest
                }
                min = val;
                have_min = 1;
            }
            else{
                queue_push(&rest, val);
            }
        }

        if (have_min){
            queue_push(&res, min);
        }

        while (queue_pop(&rest, &val) == 0){
            queue_push(q, val);
        }
    }

    *q = res;
}
