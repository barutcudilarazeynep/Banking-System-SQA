#ifndef FILE_IO_H
#define FILE_IO_H
#include "common.h"

typedef enum {
    FILE_OK, FILE_OPEN_ERROR, FILE_BAD_HEADER,
    FILE_BAD_RECORD, FILE_DUPLICATE, FILE_WRITE_ERROR
} FileResult;


FileResult load_accounts(Bank *bank, const char *path, int *error_line);


FileResult save_files(Bank *bank, const char *accounts_path, const char *history_path);

#endif
