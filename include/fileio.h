#ifndef FILEIO_H
#define FILEIO_H

#include "io.h"

#define OG_PREFIX "введённая последовательность: "
#define SORT_PREFIX "отсортированная последовательность: "

StatusIO file_save(char *path, Queue *q); 
StatusIO file_append(char *path, Queue *q); 
StatusIO file_load(char *path, Queue *og, Queue *sorted); 

#endif