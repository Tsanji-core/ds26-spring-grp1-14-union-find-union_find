#include "DS.h"

void uf_init(WeightedUF *p_uf, int n)
{
	p_uf->N = n;
	p_uf->id = (int *) malloc(sizeof(int) * n);
	p_uf->sz = (int *) malloc(sizeof(int) * n);	
	int i;
	for (i = 0; i < n; i++) {
		p_uf->id[i] = i;
		p_uf->sz[i] = 1;
	}
}

int uf_connected(WeightedUF *p_uf, int p, int q)
{
	/* Энд функцийг хэрэгжүүлнэ үү */
}

int uf_find(WeightedUF *p_uf, int p)
{
	/* Энд функцийг хэрэгжүүлнэ үү */
}

void uf_union(WeightedUF *p_uf, int p, int q)
{
	/* Энд функцийг хэрэгжүүлнэ үү */
}
