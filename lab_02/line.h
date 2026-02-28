#ifndef LINE_H
#define LINE_H

#include "error.h"

#include <stdio.h>

struct line_t
{
    int point_start;
    int point_end;
};

struct lines_arr_t
{
    line_t *arr;
    int len;
};

void init_lines(lines_arr_t &lines);
void free_lines(lines_arr_t &lines);
err_t read_lines(lines_arr_t &lines, FILE *file);

#endif // LINE_H
