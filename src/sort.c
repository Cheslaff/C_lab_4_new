#include <stddef.h>
#include "sort.h"


// сортировка прямым выбором
void select_sort(Queue *q){
    Queue res = {NULL, NULL};
    Queue rest = {NULL, NULL};
    double val;
    unsigned int n_sorted, rem, i;
    double min;
    int have_min;
    unsigned int count = 0;

    // пересчёт кол-ва элементов
    while(queue_pop(q, &val) == 0){
        queue_push(&rest, val);
        count++;
    }

    while(queue_pop(&rest, &val) == 0){
        queue_push(q, val);
    }

    for(n_sorted = 0; n_sorted < count; n_sorted++){
        rem = count - n_sorted;
        min = 0.0;
        have_min = 0;  // есть ли кандидат на мин. значение

        // сохраняем минималку, остальных в rest
        for(i = 0; i < rem; i++){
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

        while(queue_pop(&rest, &val) == 0){
            queue_push(q, val);
        }
    }

    *q = res;
}


// быстрая сортировка
void quick_sort_rec(Queue *q, unsigned int n){
    Queue less = {NULL, NULL};
    Queue more = {NULL, NULL};
    Queue half = {NULL, NULL};
    double key, val;
    unsigned int left_cnt, i = 0;
    unsigned int n_less = 0, n_eq = 1, n_more = 0;

    if (n <= 1){
        return;
    }

    // получение среднего элемента как key
    left_cnt = n / 2;
    while(i < left_cnt){
        if (queue_pop(q, &val) != 0){
            break;
        }
        queue_push(&half, val);
        i++;
    }

    queue_pop(q, &key);  // середина
    
    while(queue_pop(&half, &val) == 0){
        if (val < key){
            queue_push(&less, val);
            n_less++;
        }
        else if (val > key){
            queue_push(&more, val);
            n_more++;
        }
        else{
            n_eq++;
        }
    }

    while(queue_pop(q, &val) == 0){
        if (val < key){
            queue_push(&less, val);
            n_less++;
        }
        else if (val > key){
            queue_push(&more, val);
            n_more++;
        }
        else{
            n_eq++;
        }
    }

    // рекурсивно вызываем сортировку меньшей и большей частей
    quick_sort_rec(&less, n_less);
    quick_sort_rec(&more, n_more);

    // склеивание
    while(queue_pop(&less, &val) == 0){
        queue_push(q, val);
    }
    for(i = 0; i < n_eq; i++){
        queue_push(q, key);
    }
    while(queue_pop(&more, &val) == 0){
        queue_push(q, val);
    }
}

void quick_sort(Queue *q){
    Queue rest = {NULL, NULL};
    double val;
    unsigned int cnt = 0;

    while(queue_pop(q, &val) == 0){
        queue_push(&rest, val);
        cnt++;
    }
    while(queue_pop(&rest, &val) == 0){
        queue_push(q, val);
    }

    quick_sort_rec(q, cnt);
}