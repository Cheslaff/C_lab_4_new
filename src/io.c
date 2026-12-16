#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include "io.h"


char *io_message(StatusIO status)
{
    switch (status) {
        case io_ok:
            return "успешно";
        case io_eof:
            return "ввод завершён";
        case io_long:
            return "слишком длинная строка";
        case io_bad_num:
            return "нужны числа через пробел (дробная часть через точку)";
        case io_many:
            return "слишком много чисел (или не хватило памяти)";
        case io_file_:
            return "не удалось прочитать или записать файл";
    }
    return "неизвестная ошибка";
}


StatusIO print_queue(FILE *out_stream, Queue *q){
    for (Node *n = q->start; n != NULL; n = n->next){
        if (fprintf(out_stream, "%.15g ", n->value) < 0){
            return io_file_;
        }
    }
    if (fputc('\n', out_stream) == EOF){
        return io_file_;
    }
    return io_ok;
}

StatusIO read_line(FILE *stream, char *str, unsigned int size){
    unsigned int i = 0;
    int c;

    while((c = fgetc(stream)) != EOF && c != '\n'){
        if (i < size - 1){
            str[i] = (char)c;
        }
        i++;
    }

    if (c == EOF && i == 0){
        return io_eof;
    }
    if (i > size - 1){
        return io_long;
    }
    str[i] = '\0';
    return io_ok;
}

StatusIO parse_numbers(char *str, Queue *q){
    const char *p = str;
    char *end;
    double val;
    StatusIO status = io_ok;
    unsigned int count = 0;

    while (status == io_ok){
        while (isspace((unsigned char)*p)){
            p++;
        }
        if (*p == '\0'){
            break;
        }

        val = strtod(p, &end);

        if (end == p || (*end != '\0' && !isspace((unsigned char)*end)) || !isfinite(val)){
            status = io_bad_num;
        }
        else if (count >= MAX_NUMBERS || queue_push(q, val) != 0){
            status = io_many;
        }
        else{
            count++;
        }
        p = end;
    }

    if (status == io_ok && count == 0){
        status = io_bad_num;
    }
    if (status != io_ok){
        double dummy;
        while (queue_pop(q, &dummy) == 0){}
    }
    return status;
}
