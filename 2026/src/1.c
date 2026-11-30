#include "bench.h"
#include "io.h"

static uint64_t solve_part1(const char *data, size_t len)
{
    (void)data;
    (void)len;
    return 0;
}

static uint64_t solve_part2(const char *data, size_t len)
{
    (void)data;
    (void)len;
    return 0;
}

int main(int argc, char **argv)
{
    const char *path = (argc > 1) ? argv[1] : "inputs/1.txt";

    uint64_t total = tic();
    InputBuffer in = io_read_file(path);
    toc("I/O");

    tic();
    uint64_t p1 = solve_part1(in.data, in.len);
    toc("Part 1");

    tic();
    uint64_t p2 = solve_part2(in.data, in.len);
    toc("Part 2");

    toc_from(total, "Total");
    printf("P1: %llu | P2: %llu\n", (unsigned long long)p1, (unsigned long long)p2);

    io_free(&in);
    return 0;
}
