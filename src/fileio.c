#include <stdio.h>
#include <string.h>
#include "fileio.h"


static void queue_clear(Queue *q){
    double dummy;
    while (queue_pop(q, &dummy) == 0){}
}


StatusIO write_row(char *path, char *mode, char *prefix, Queue *q){
    StatusIO status;
    FILE *file = fopen(path, mode);
    if (file == NULL){
        return io_file_;
    }
    status = io_ok;
    if (fprintf(file, "%s", prefix) < 0){
        status = io_file_;
    }
    else{
        status = print_queue(file, q);
    }
    if (fclose(file) != 0){
        status = io_file_;
    }
    return status;
}

StatusIO load_row(FILE *file, char *prefix, Queue *q){
    char line[LINE_SIZE];
    unsigned int n = (unsigned int)strlen(prefix);

    if (read_line(file, line, sizeof(line)) != io_ok){
        return io_file_;
    }
    if (strncmp(line, prefix, n) != 0){
        return io_file_;
    }
    if (parse_numbers(line + n, q) != io_ok){
        return io_file_;
    }
    return io_ok;
}


StatusIO file_save(char *path, Queue *q){
    return write_row(path, "w", OG_PREFIX, q);
}

StatusIO file_append(char *path, Queue *q){
    return write_row(path, "a", SORT_PREFIX, q);
}

StatusIO file_load(char *path, Queue *og, Queue *sorted){
    FILE *file = fopen(path, "r");
    StatusIO status;
    if (file == NULL){
        return io_file_;
    }
    status = load_row(file, OG_PREFIX, og);
    if (status == io_ok){
        status = load_row(file, SORT_PREFIX, sorted);
    }
    fclose(file);

    if (status != io_ok){
        queue_clear(og);
        queue_clear(sorted);
    }
    return status;
}
