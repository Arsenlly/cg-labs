#include "line.h"
#include "error.h"

#include <stdio.h>
#include <stdlib.h>

void init_lines(lines_arr_t &lines)
{
    lines.arr = NULL;
    lines.len = 0;
}

void free_lines(lines_arr_t &lines)
{
    free(lines.arr);
    init_lines(lines);
}

err_t allocate_lines_arr(line_t *&arr_lines, const int n_lines)
{
    arr_lines = (line_t *)malloc(sizeof(line_t) * n_lines);
    if (!arr_lines)
        return ERR_MEMORY;

    return ERR_OK;
}

err_t read_line(line_t &line, FILE *file)
{
    if (fscanf(file, "%d %d", &line.point_start, &line.point_end) != 2)
        return ERR_READ_FILE;
    return ERR_OK;
}

err_t read_n_lines(int &n_lines, FILE *file)
{
    err_t rc = ERR_OK;
    if (fscanf(file, "%d", &n_lines) != 1)
        rc = ERR_READ_FILE;
    else
    {
        if (n_lines <= 0)
            rc = ERR_RANGE_N_LINES;
    }
    return rc;
}

err_t read_lines(lines_arr_t &lines, FILE *file)
{
    err_t rc = ERR_OK;

    rc = read_n_lines(lines.len, file);
    if (!rc)
    {
        rc= allocate_lines_arr(lines.arr, lines.len);
        if (!rc)
        {
            for (int i = 0;!rc && i < lines.len;i++)
            {
                rc = read_line(lines.arr[i], file);
            }
            if (rc)
                free_lines(lines);
        }
    }

    return rc;
}
