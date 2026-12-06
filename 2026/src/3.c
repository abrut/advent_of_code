#include "bench.h"
#include "io.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define MAP_SIZE 256

uint8_t solve1(const char *data, size_t len, int *res)
{
    tic();

    uint8_t map[MAP_SIZE][MAP_SIZE] = {0};

    int x = 0, y = 0;

    for (size_t i = 0; i < len; i++)
    {
        // printf("%c", data[i]);
        if (data[i] == '#')
        {
            map[y][x++] = 1;
        }
        else if (data[i] == '.')
        {
            x++;
        }
        else if (data[i] == '\n')
        {
            x = 0;
            y++;
        }
    }
    toc("Parsing");

    tic();
    for (x = 0; x < MAP_SIZE; x++)
    {
        for (y = 0; y < MAP_SIZE; y++)
        {
            if (map[y][x] == 0)
                continue;
            if (map[y][x] == 1)
            {
                for (int i = 1; i + x < MAP_SIZE && i + y < MAP_SIZE; i++)
                {
                    if (map[y + i][x] && map[y][x + i] && map[y + i][x + i])
                    {
                        *res = *res + 1;
                    }
                }
            }
        }
    }

    toc("Solve");

    return 0;
}

uint8_t solve2(const char *data, size_t len, int *res)
{
    tic();

    uint8_t map[MAP_SIZE][MAP_SIZE] = {0};

    int x = 0, y = 0;

    for (size_t i = 0; i < len; i++)
    {
        // printf("%c", data[i]);
        if (data[i] == '#')
        {
            map[y][x++] = 1;
        }
        else if (data[i] == '.')
        {
            x++;
        }
        else if (data[i] == '\n')
        {
            x = 0;
            y++;
        }
    }
    toc("Parsing");

    tic();
    for (x = 0; x < MAP_SIZE; x++)
    {
        for (y = 0; y < MAP_SIZE; y++)
        {
            if (map[y][x] == 0)
                continue;

            for (int i = 1; i + x < MAP_SIZE; i++)
            {
                for (int j = 0; y + i + j < MAP_SIZE; j++)
                {
                    int x_2 = x + i;
                    int y_2 = y + j;

                    int x_3 = x - j;
                    int y_3 = y + i;

                    int x_4 = x + i - j;
                    int y_4 = y + i + j;

                    if (x_2 >= 0 && y_2 >= 0 && x_3 >= 0 && y_3 >= 0 && x_4 >= 0 && y_4 >= 0)
                    {
                        if (map[y_2][x_2] == 1 && map[y_3][x_3] == 1 && map[y_4][x_4])
                            *res = *res + 1;
                    }
                }
            }
        }
    }
    toc("Solve");

    return 0;
}

int main(int argc, char **argv)
{
    const char *path = (argc > 1) ? argv[1] : "inputs/3.txt";
    uint8_t status = 0;

    InputBuffer in = io_read_file(path);

    int res = 0;
    status |= solve2(in.data, in.len, &res);

    fprintf(stdout, "Result = %d\n", res);

    io_free(&in);
    return status;
}
