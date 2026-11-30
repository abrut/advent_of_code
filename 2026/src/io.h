#ifndef AOC_IO_H
#define AOC_IO_H

// this file contains generated code

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char *data;
    size_t len;
} InputBuffer;

static inline InputBuffer io_read_file(const char *path)
{
    FILE *f = fopen(path, "rb");

    if (!f)
    {
        perror("fopen");
        exit(1);
    }

    if (fseek(f, 0, SEEK_END) != 0)
    {
        perror("fseek");
        fclose(f);
        exit(1);
    }

    long raw_len = ftell(f);

    if (raw_len < 0)
    {
        perror("ftell");
        fclose(f);
        exit(1);
    }

    rewind(f);

    size_t len = (size_t)raw_len;

    char *buf = (char *)malloc(len + 64);
    if (!buf)
    {
        perror("malloc");
        fclose(f);
        exit(1);
    }

    size_t n = fread(buf, 1, len, f);
    fclose(f);

    memset(buf + n, 0, 64);

    return (InputBuffer){.data = buf, .len = n};
}

static inline void io_free(InputBuffer *buf)
{
    free(buf->data);
    buf->data = NULL;
    buf->len = 0;
}

// advances pointer
static inline void io_skip_ws(const char **p)
{
    const char *s = *p;
    while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r')
    {
        s++;
    }
    *p = s;
}

// advances pointer to the start of the next line
static inline void io_next_line(const char **p)
{
    const char *s = *p;

    while (*s && *s != '\n')
        s++;

    if (*s == '\n')
        s++;

    *p = s;
}

/* Branch-friendly unsigned 64-bit integer parser; advances *p */
static inline uint64_t io_parse_u64(const char **p)
{
    const char *s = *p;
    uint64_t val = 0;
    while ((unsigned)(*s - '0') < 10u)
    {
        val = val * 10ULL + (uint64_t)(*s - '0');
        s++;
    }
    *p = s;
    return val;
}

/* Branch-friendly signed 64-bit integer parser; advances *p */
static inline int64_t io_parse_i64(const char **p)
{
    const char *s = *p;
    int64_t sign = 1;
    if (*s == '-')
    {
        sign = -1;
        s++;
    }
    else if (*s == '+')
    {
        s++;
    }
    uint64_t val = 0;
    while ((unsigned)(*s - '0') < 10u)
    {
        val = val * 10ULL + (uint64_t)(*s - '0');
        s++;
    }
    *p = s;
    return sign * (int64_t)val;
}

#endif /* AOC_IO_H */
