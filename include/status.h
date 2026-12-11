#ifndef STATUS_H
#define STATUS_H

// статус коды
typedef enum{
    ok, // 0
    error // 1
} Status;

typedef enum{
    io_ok,
    io_eof, // !сигнал на выход, не статус ошибки!!
    io_long, // слишком длинная строка
    io_many,  // слишком много чисел
    io_bad_num, // число неправильного формата
    io_file_,  // проблема с файлом
} StatusIO;

#define MAX_NUMBERS 10000
#define LINE_SIZE (25 * MAX_NUMBERS + 1)

#endif