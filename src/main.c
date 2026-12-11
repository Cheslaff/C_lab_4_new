#include <stdio.h>
#include <string.h>
#include "fileio.h"
#include "io.h"
#include "queue.h"
#include "sort.h"

#define RES_FILE "./results/result.txt"

char line[LINE_SIZE];

int main(int argc, char *argv[]){
    Queue queue, sorted;
    StatusIO status;
    queue_init(&queue);
    queue_init(&sorted);

    if (argc > 1){
        if (argc != 3 || strcmp(argv[1], "--file") != 0){
            printf("Неправильное использование\n");
            return error;
        }
        status = file_load(argv[2], &queue, &sorted);
        if (status != io_ok){
            printf("Ошибка: %s\n", io_message(status));
            return error;
        }
        printf("Исходная последовательность: ");
        print_queue(stdout, &queue);
        printf("Отсортированная последовательность: ");
        print_queue(stdout, &sorted);
        queue_clear(&queue);
        queue_clear(&sorted);
        return ok;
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
        }
        else{
            print_queue(stdout, &queue);
            status = file_save(RES_FILE, &queue);

            select_sort(&queue);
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
        if (read_line(stdin, line, sizeof(line)) != io_ok || strcmp(line, "y") != 0){
            break;
        }
    }

    return ok;
}
