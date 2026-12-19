#include "bench.h"
#include "io.h"
#include <stdint.h>

#define MAX_VAL 5000

static int adj[MAX_VAL][4], dist[2][MAX_VAL], q[MAX_VAL];
static uint8_t deg[MAX_VAL];
static int total = 0;

static uint8_t add_edge(int u, int v)
{
    for (uint8_t i = 0; i < deg[u]; i++)
    {
        if (adj[u][i] == v)
            return 1;
    }

    if (deg[u] == 0)
        total++;
    if (deg[v] == 0)
        total++;

    adj[u][deg[u]++] = v;
    adj[v][deg[v]++] = u;

    return 0;
}

static int common_neighbor(int u, int v, int exclude)
{
    for (uint8_t i = 0; i < deg[u]; i++)
    {
        int cand = adj[u][i];
        if (cand == exclude)
            continue;
        for (uint8_t j = 0; j < deg[v]; j++)
        {
            if (adj[v][j] == cand)
                return cand;
        }
    }
    return -1;
}

uint8_t solve(char *data, int len, int *res)
{
    tic();
    const char *p = data;
    (void)len;
    while (*p)
    {
        io_skip_ws(&p);
        if (!*p)
            break;

        uint64_t u = io_parse_u64(&p);
        if (*p != '-')
        {
            io_next_line(&p);
            continue;
        }
        p++;

        while (1)
        {
            const char *before = p;
            uint64_t v = io_parse_u64(&p);
            if (p == before)
                break;

            if (add_edge(u, v) != 0)
                return 1;

            if (*p != ',')
                break;
            p++;
        }
    }
    toc("Parsing");

    tic();

    int n = 1;
    while (n * n < total)
        n++;

    int curr = -1;
    for (int id = 0; id < MAX_VAL; id++)
    {
        if (deg[id] == 2)
        {
            curr = id;
            break;
        }
    }

    int steps = (n - 1) / 2;
    int prev_a = -1;
    int prev_b = -1;

    for (int s = 0; s < steps; s++)
    {
        int fwd[2];
        int f = 0;

        for (uint8_t i = 0; i < deg[curr]; i++)
        {
            int v = adj[curr][i];
            if (v != prev_a && v != prev_b && f < 2)
                fwd[f++] = v;
        }

        int next = common_neighbor(fwd[0], fwd[1], curr);

        prev_a = fwd[0];
        prev_b = fwd[1];
        curr = next;
    }

    *res = curr;

    toc("Solve");

    return 0;
}

uint8_t solve2(char *data, int len, int *rx, int *ry)
{
    (void)len;
    int total = 0;
    const char *p = data;

    tic();
    while (*p)
    {
        io_skip_ws(&p);
        if (!*p)
            break;

        int u = (int)io_parse_u64(&p);
        p++;

        while (1)
        {
            int v = (int)io_parse_u64(&p);
            int dup = 0;
            for (int i = 0; i < deg[u]; i++)
                dup |= (adj[u][i] == v);
            if (!dup)
            {
                if (!deg[u])
                    total++;
                if (!deg[v])
                    total++;
                adj[u][deg[u]++] = v;
                adj[v][deg[v]++] = u;
            }
            if (*p != ',')
                break;
            p++;
        }
    }
    toc("Parsing");

    tic();
    int n = 1, c[2] = {0, 0};
    while (n * n < total)
        n++;
    for (int id = 0; id < MAX_VAL; id++)
        if (deg[id] == 2)
        {
            c[0] = id;
            break;
        }

    for (int k = 0; k < 2; k++)
    {
        memset(dist[k], -1, sizeof(dist[k]));
        int h = 0, t = 0;
        dist[k][c[k]] = 0;
        q[t++] = c[k];
        while (h < t)
        {
            int u = q[h++];
            for (int i = 0; i < deg[u]; i++)
            {
                int v = adj[u][i];
                if (dist[k][v] < 0)
                {
                    dist[k][v] = dist[k][u] + 1;
                    q[t++] = v;
                }
            }
        }
        if (!k)
            for (int id = 0; id < MAX_VAL; id++)
                if (deg[id] == 2 && dist[0][id] == n - 1)
                {
                    c[1] = id;
                    break;
                }
    }

    const int ids[4] = {1, 2, 3, 2026};
    const int tx[3] = {47, 29, 56}, ty[3] = {30, 59, 35};
    int lx[4], ly[4];

    for (int i = 0; i < 4; i++)
    {
        lx[i] = (dist[0][ids[i]] - dist[1][ids[i]] + n - 1) / 2;
        ly[i] = (dist[0][ids[i]] + dist[1][ids[i]] - n + 1) / 2;
    }

    for (int m = 0; m < 8; m++)
    {
        int sw = m & 1, sx = (m & 2) ? -1 : 1, sy = (m & 4) ? -1 : 1;
        int ax[4], ay[4];
        for (int i = 0; i < 4; i++)
        {
            ax[i] = sx * (sw ? ly[i] : lx[i]);
            ay[i] = sy * (sw ? lx[i] : ly[i]);
        }
        int dx = tx[0] - ax[0], dy = ty[0] - ay[0];
        if (ax[1] + dx == tx[1] && ay[1] + dy == ty[1] && ax[2] + dx == tx[2] &&
            ay[2] + dy == ty[2])
        {
            *rx = ax[3] + dx;
            *ry = ay[3] + dy;
            break;
        }
    }

    toc("Solve");
    return 0;
}
int main(int argc, char **argv)
{
    const char *path = (argc > 1) ? argv[1] : "inputs/6.txt";
    uint8_t status = 0;

    InputBuffer in = io_read_file(path);

    int x = 0, y = 0;
    status |= solve2(in.data, in.len, &x, &y);

    // fprintf(stdout, "Result = %d\n", res);
    fprintf(stdout, "Result = %d,%d\n", x, y);

    io_free(&in);
    return status;
}
