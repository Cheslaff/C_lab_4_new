#include <stdio.h>
#include <string.h>
#include "fileio.h"
#include "io.h"
#include "queue.h"
#include "sort.h"

#define RES_FILE "./results/result.txt"

char line[LINE_SIZE];

static void queue_clear(Queue *q){
    double dummy;
    while (queue_pop(q, &dummy) == 0){}
}

int main(int argc, char *argv[]){
    Queue queue = {NULL, NULL};
    Queue sorted = {NULL, NULL};
    StatusIO status;
    int repeat = 0;

    if (argc > 1){
        if (argc != 3 || strcmp(argv[1], "--file") != 0){
            printf("Неправильное использование\n");
            return 1;
        }
        status = file_load(argv[2], &queue, &sorted);
        if (status != io_ok){
            printf("Ошибка: %s\n", io_message(status));
            queue_clear(&queue);
            queue_clear(&sorted);
            return 1;
        }
        printf("Исходная последовательность: ");
        print_queue(stdout, &queue);
        printf("Отсортированная последовательность: ");
        print_queue(stdout, &sorted);
        queue_clear(&queue);
        queue_clear(&sorted);
        return 0;
    }

    // базовая работа без аргументоу
    while (1){
        printf("Введите числа через пробел: ");
        fflush(stdout);

        status = read_line(stdin, line, sizeof(line));
        if (status == io_eof){
            break;
        }
        if (status == io_ok){
            status = parse_numbers(line, &queue);
        }

        if (status != io_ok){
            printf("Ошибка: %s\n", io_message(status));
            queue_clear(&queue);
        }
        else{
            print_queue(stdout, &queue);
            status = file_save(RES_FILE, &queue);

            quick_sort(&queue);
            print_queue(stdout, &queue);
            if (status == io_ok){
                status = file_append(RES_FILE, &queue);
            }
            if (status != io_ok){
                printf("Ошибка: %s\n", io_message(status));
            }
            queue_clear(&queue);
        }

        printf("Повторить? (y/n): ");
        fflush(stdout);
        
        while (1){
            status = read_line(stdin, line, sizeof(line));

            if (status == io_eof){
                repeat = 0;
                break;
            }
            if (status == io_ok && strcmp(line, "y") == 0){
                repeat = 1;
                break;
            }
            if (status == io_ok && strcmp(line, "n") == 0){
                repeat = 0;
                break;
            }

            if (status == io_long){
                printf("Ошибка: %s\n", io_message(status));
            }
            else{
                printf("Некорректный ввод, введите 'y' или 'n'\n");
            }
            printf("Повторить? (y/n): ");
            fflush(stdout);
        }

        if (!repeat){
            break;
        }
    }

    return 0;
}
