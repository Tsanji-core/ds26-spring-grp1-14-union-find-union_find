#pragma GCC optimize("O2")
#include <stdio.h>
#include <stdlib.h>
#include "DS.h"

void uf_init(WeightedUF *p_uf, int n)
{
    if (p_uf == NULL) return;
    p_uf->N = n;
    p_uf->id = (int *)malloc(sizeof(int) * (size_t)n);
    p_uf->sz = (int *)malloc(sizeof(int) * (size_t)n);
    if (p_uf->id == NULL || p_uf->sz == NULL) {
        fprintf(stderr, "memory allocation failed\n");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        p_uf->id[i] = i;
        p_uf->sz[i] = 1;
    }
}

int uf_find(WeightedUF *p_uf, int p);

/* p, q орой нэг олонлогт байвал 1, үгүй бол 0 буцаана */
int uf_connected(WeightedUF *p_uf, int p, int q)
{
    return uf_find(p_uf, p) == uf_find(p_uf, q);
}

/* Үндэс оройг олно (path compression: path halving, давталтаар) */
int uf_find(WeightedUF *p_uf, int p)
{
    int *id = p_uf->id;
    while (id[p] != p) {
        id[p] = id[id[p]];
        p = id[p];
    }
    return p;
}

/* Weighted union by size */
void uf_union(WeightedUF *p_uf, int p, int q)
{
    int rp = uf_find(p_uf, p);
    int rq = uf_find(p_uf, q);
    if (rp == rq) return;
    if (p_uf->sz[rp] < p_uf->sz[rq]) {
        p_uf->id[rp] = rq;
        p_uf->sz[rq] += p_uf->sz[rp];
    } else {
        p_uf->id[rq] = rp;
        p_uf->sz[rp] += p_uf->sz[rq];
    }
}
