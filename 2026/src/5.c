#include "bench.h"
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define MAX_VAL 10000

typedef enum
{
    APPEND,
    MUL,
    DIV,
    REPLACE,
    OCT,
    BKSP
} Code;

// [/2] [0->1] [1->9] [bksp] [*5] [2] [9] [*8] [oct]

#define NUM_BUTTONS 9
#define DEPTH UINT_MAX

const struct
{
    Code o;
    uint64_t a;
    uint64_t b;
} Node[] = {{DIV, 2, 0},    {REPLACE, 0, 1}, {REPLACE, 1, 9}, {BKSP, 0, 0}, {MUL, 5, 0},
            {APPEND, 2, 0}, {APPEND, 9, 0},  {MUL, 8, 0},     {OCT, 0, 0}};

static uint64_t apply(uint64_t val, int i)
{
    if (val >= MAX_VAL)
        return val;

    switch (Node[i].o)
    {
    case APPEND:
        if (val == 0)
            return Node[i].a;
        else if (val * 10 + Node[i].a >= MAX_VAL)
            return val;
        else
            return val * 10 + Node[i].a;

    case MUL:
        if (val * Node[i].a >= MAX_VAL)
            return val;
        else
            return val * Node[i].a;

    case DIV:
        if (Node[i].a > 0)
            if (val / Node[i].a >= MAX_VAL)
                return val;
            else
                return val / Node[i].a;
        else
            perror("Division by zero");

    case REPLACE:
        if (val == 0 && Node[i].a == 0)
            return Node[i].b;

        uint64_t t = val;
        uint64_t cmpt = 1;

        while (t > 0)
        {
            if (t % 10 == Node[i].a)
                val = val - (Node[i].a * cmpt) + (Node[i].b * cmpt);

            t /= 10;
            cmpt *= 10;
        }
        return val;

    case OCT:
        uint64_t res = 0;
        t = 1;
        while (val > 0)
        {
            res += (val % 8) * t;
            val /= 8;
            t *= 10;
        }
        return res;

    case BKSP:
        return (val - (val % 10)) / 10;
    }
    return val;
}

static void explore(uint64_t val, int depth, uint8_t *visited)
{
    if (val < MAX_VAL)
        visited[val] = 1;
    if (depth == DEPTH)
        return;
    for (int i = 0; i < NUM_BUTTONS; i++)
    {
        uint64_t next = apply(val, i);
        if (next < MAX_VAL && visited[next] == 0)
            explore(next, depth + 1, visited);
    }
}

static uint8_t solve(int *res)
{

    uint8_t visited[MAX_VAL] = {0};

    explore(0, 0, visited);

    for (int i = 0; i < MAX_VAL; i++)
        if (visited[i])
            (*res) += i;

    return 0;
}

int main()
{
    uint8_t status = 0;

    int res = 0;
    tic();
    status |= solve(&res);
    toc("Res");

    fprintf(stdout, "Result = %d\n", res);

    return status;
}
