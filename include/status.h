#ifndef STATUS_H
#define STATUS_H


typedef enum{
    io_ok,
    io_eof, // !сигнал на выход, не статус ошибки!!
    io_long, // слишком длинная строка
    io_many,  // слишком много чисел
    io_bad_num, // число неправильного формата
    io_file_,  // проблема с файлом
} StatusIO;

#define MAX_NUMBERS 50000
#define LINE_SIZE (25 * MAX_NUMBERS + 1)

#endif