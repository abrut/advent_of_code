#include "bench.h"
#include "io.h"
#include <stdint.h>

static uint8_t solve1(const char *data, size_t len, int *res)
{
    const int length = 6;
    const char colors_list[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

    const char *p = data;
    const char *end = data + len;

    while (p < end)
    {
        io_skip_ws(&p);

        if (p >= end)
            break;

        const char color = *p++;

        while (colors_list[++*res % length] != color)
            ;
    }

    return 0;
}

static uint8_t solve2(const char *data, size_t len, uint64_t *res)
{
    uint64_t counts[6] = {0};

    for (size_t i = 0; i < len; i++)
    {
        switch (data[i])
        {
        case 'r':
            counts[0]++;
            break;
        case 'o':
            counts[1]++;
            break;
        case 'y':
            counts[2]++;
            break;
        case 'g':
            counts[3]++;
            break;
        case 'b':
            counts[4]++;
            break;
        case 'v':
            counts[5]++;
            break;
        }
    }

    uint8_t pos = 0;

    for (uint8_t n = 0; n < 6; n++)
    {
        for (uint8_t i = 6; i > 0; i--)
        {
            uint8_t color = (pos + i) % 6;

            if (counts[color] > 0)
            {
                *res += i + (counts[color] - 1) * 6;
                pos = color;
                counts[color] = 0;
                break;
            }
        }
    }

    return 0;
}

int main(int argc, char **argv)
{
    const char *path = (argc > 1) ? argv[1] : "inputs/2.txt";
    uint8_t status = 0;

    InputBuffer in = io_read_file(path);

    uint64_t res = 0;
    tic();
    status |= solve2(in.data, in.len, &res);
    toc("Res");

    fprintf(stdout, "Result = %llu\n", res);

    io_free(&in);
    return status;
}
