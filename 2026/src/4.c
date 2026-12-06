#include "bench.h"
#include "io.h"

#include "bench.h"
#include "io.h"
#include <stdint.h>

// #define MAX_LENGTH 8
#define MAX_LENGTH 24009

static uint8_t solve1(const char *data, size_t len, uint64_t *res)
{
    int word[MAX_LENGTH] = {0};
    uint8_t local_index = 0;

    for (size_t i = 0; i < len; i++)
    {
        if (data[i] != '\n')
        {
            word[local_index++] = data[i];
        }
        else
        {
            for (int k = 1; k <= local_index; k++)
            {
                int8_t works = 1;

                for (int offset = 0; offset < k; offset++)
                {
                    char c = '?';

                    for (int j = offset; j < local_index; j += k)
                    {
                        if (word[j] == '?')
                            continue;
                        else if (c == '?')
                            c = word[j];
                        else if (word[j] != c)
                        {
                            works = 0;
                            break;
                        }
                        if (!works)
                            break;
                    }
                }
                if (works)
                {
                    (*res) += k;
                    break;
                }
            }

            local_index = 0;
        }
    }
    return 0;
}

static uint8_t solve2(const char *data, size_t len, uint64_t *res)
{
    int word[MAX_LENGTH] = {0};
    int local_index = 0;

    for (size_t i = 0; i < len; i++)
    {
        if (data[i] != '\n')
        {
            word[local_index++] = data[i];
        }
        else
        {
            for (int k = 1; k <= local_index; k++)
            {
                int8_t works = 1;

                for (int offset = 0; offset < k; offset++)
                {
                    char c = '?';

                    for (int j = offset; j < local_index; j += k)
                    {
                        if (word[j] == '?')
                            continue;
                        else if (c == '?')
                            c = word[j];
                        else if (word[j] != c)
                        {
                            works = 0;
                            break;
                        }
                        if (!works)
                            break;
                    }
                }
                if (works)
                {
                    (*res) = k;
                    break;
                }
            }

            // local_index = 0;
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
    toc("Res w/ parsing");

    fprintf(stdout, "Result = %llu\n", res);

    io_free(&in);
    return status;
}
