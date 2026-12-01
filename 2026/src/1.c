#include "bench.h"
#include "io.h"
#include <stdint.h>
#include <stdio.h>

static uint8_t mult_most_common_3_elements(const char *data, size_t len, uint32_t *res)
{
    const char *p = data;
    const char *end = data + len;

    uint8_t cmpts[1000] = {0};

    uint32_t observed_max = 0;

    while (p < end)
    {
        io_skip_ws(&p);

        if (p >= end)
            break;

        uint32_t num = (uint32_t)io_parse_u64(&p);
        // printf("%d\n", num);

        cmpts[num]++;

        if (num > observed_max)
            observed_max = num;
    }

    // toc("I/O");

    // tic();

    uint64_t top[3] = {0, 0, 0};

    for (size_t i = 0; i <= observed_max; i++)
    {
        uint32_t c = cmpts[i];
        if (c > (top[2] >> 32))
        {
            top[2] = (((uint64_t)c << 32)) | i;
            if (top[2] > top[1])
            {
                uint64_t t = top[1];
                top[1] = top[2];
                top[2] = t;
            }
            if (top[1] > top[0])
            {
                uint64_t t = top[0];
                top[0] = top[1];
                top[1] = t;
            }
        }
    }

    *res = (uint32_t)top[0] * (uint32_t)top[1] * (uint32_t)top[2];

    return 0;
}

static uint8_t mult_least_common_3_elements(const char *data, size_t len, uint32_t *res)
{
    const char *p = data;
    const char *end = data + len;

    uint8_t cmpts[1000] = {0};

    uint32_t observed_max = 0;

    while (p < end)
    {
        io_skip_ws(&p);

        if (p >= end)
            break;

        uint32_t num = (uint32_t)io_parse_u64(&p);
        // printf("%d\n", num);

        cmpts[num]++;

        if (num > observed_max)
            observed_max = num;
    }

    uint64_t bottom[3] = {((uint64_t)UINT32_MAX << 32), ((uint64_t)UINT32_MAX << 32),
                          ((uint64_t)UINT32_MAX << 32)};

    for (size_t i = 0; i <= observed_max; i++)
    {
        uint32_t c = cmpts[i];
        if (c < (bottom[2] >> 32) && c != 0)
        {
            bottom[2] = (((uint64_t)c << 32)) | i;
            if (bottom[2] < bottom[1])
            {
                uint64_t t = bottom[1];
                bottom[1] = bottom[2];
                bottom[2] = t;
            }
            if (bottom[1] < bottom[0])
            {
                uint64_t t = bottom[0];
                bottom[0] = bottom[1];
                bottom[1] = t;
            }
        }
    }

    *res = (uint32_t)bottom[0] * (uint32_t)bottom[1] * (uint32_t)bottom[2];

    return 0;
}

int main(int argc, char **argv)
{
    const char *path = (argc > 1) ? argv[1] : "inputs/1.txt";
    uint8_t status = 0;

    // tic();
    InputBuffer in = io_read_file(path);
    // toc("I/O");

    // tic();
    // uint32_t res = 0;
    // status |= mult_most_common_3_elements(in.data, in.len, &res);
    // toc("Solve");

    uint32_t res = 0;
    status |= mult_least_common_3_elements(in.data, in.len, &res);

    fprintf(stdout, "Result = %d\n", res);

    io_free(&in);
    return status;
}
