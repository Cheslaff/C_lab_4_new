#ifndef IO_H
#define IO_H

#include "status.h"
#include "queue.h"
# include <stdio.h>

char *io_message(StatusIO status);
StatusIO read_line(FILE *stream, char *str, unsigned int size);
StatusIO parse_numbers(char *str, Queue *q);
StatusIO print_queue(FILE *out_stream, Queue *q);

#endif