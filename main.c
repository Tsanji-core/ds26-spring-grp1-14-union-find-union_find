#pragma GCC optimize("O2")
#include <stdio.h>
#include <stdlib.h>
#include "DS.h"

/* DS.h-д зарлагдсан функцүүдтэй ижил зарлал (аюулгүй байлгахын тулд) */
void uf_init(WeightedUF *p_uf, int n);
int uf_find(WeightedUF *p_uf, int p);
void uf_union(WeightedUF *p_uf, int p, int q);

/* Хурдан оролт: fread-ээр буфер руу уншиж тоог гараар задлана */
static char ibuf[1 << 16];
static size_t ipos = 0, ilen = 0;

static int next_char(void)
{
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

/* Бүхэл тоо уншина. Амжилттай бол 1, оролт дууссан бол 0 буцаана */
static int read_int(int *out)
{
    int c = next_char();
    while (c != -1 && c != '-' && (c < '0' || c > '9'))
        c = next_char();
    if (c == -1) return 0;
    int neg = 0;
    if (c == '-') { neg = 1; c = next_char(); }
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = next_char();
    }
    *out = neg ? -v : v;
    return 1;
}

int main(void)
{
    int N, M;
    if (!read_int(&N) || !read_int(&M)) return 0;

    long long cells = (long long)N * N;
    int TOP = (int)cells;
    int BOTTOM = (int)cells + 1;

    WeightedUF uf;
    uf_init(&uf, (int)cells + 2);
    /* Нээлттэй нүднүүдийг bitset-ээр хадгална (санах ой бага, cache-д багтана) */
    unsigned char *open = (unsigned char *)calloc((size_t)(cells / 8 + 1), 1);
    if (open == NULL) return 1;

    static const int dx[4] = {-1, 1, 0, 0};
    static const int dy[4] = {0, 0, -1, 1};

    int answer = -1;
    for (int i = 1; i <= M; i++) {
        int x, y;
        if (!read_int(&x) || !read_int(&y)) break;
        if (x < 0 || x >= N || y < 0 || y >= N) continue;

        int id = x * N + y;
        if (open[id >> 3] & (1u << (id & 7))) continue;
        open[id >> 3] |= (unsigned char)(1u << (id & 7));

        if (x == 0)     uf_union(&uf, id, TOP);
        if (x == N - 1) uf_union(&uf, id, BOTTOM);

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx < 0 || nx >= N || ny < 0 || ny >= N) continue;
            int nid = nx * N + ny;
            if (open[nid >> 3] & (1u << (nid & 7)))
                uf_union(&uf, id, nid);
        }

        if (uf_find(&uf, TOP) == uf_find(&uf, BOTTOM)) {
            answer = i;
            break;
        }
    }

    printf("%d\n", answer);
    free(open);
    free(uf.id);
    free(uf.sz);
    return 0;
}
