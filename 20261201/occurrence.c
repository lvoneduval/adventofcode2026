#include <stdlib.h>
#include "occurrence.h"

static size_t   count_values(const int *tab, size_t len)
{
    if (len == 0)
        return (0);
    size_t cnt = 1;

    for (size_t i = 1; i < len; i++)
        if (tab[i] != tab[i - 1])
            cnt++;
    return (cnt);
}

occurrence_t    *count_sorted_occurrences(const int *tab, size_t len, size_t *out_len)
{
    size_t        occ_i = 0;
    occurrence_t *occ;

    *out_len = count_values(tab, len);
    if (*out_len == 0 || !(occ = malloc(*out_len * sizeof *occ)))
        return (NULL);
    occ[0].value = tab[0];
    occ[0].count = 1;
    for (size_t i = 1; i < len; i++)
    {
        if (occ[occ_i].value != tab[i])
        {
            occ_i++;
            occ[occ_i].value = tab[i];
            occ[occ_i].count = 1;
        }
        else
            occ[occ_i].count++;
    }
    return (occ);
}

static int      cmp_most(const void *a, const void *b)
{
    const occurrence_t *x = a;
    const occurrence_t *y = b;

    if (x->count != y->count)
        return ((x->count < y->count) - (x->count > y->count));
    return ((x->value > y->value) - (x->value < y->value));
}

static int      cmp_least(const void *a, const void *b)
{
    const occurrence_t *x = a;
    const occurrence_t *y = b;

    if (x->count != y->count)
        return ((x->count > y->count) - (x->count < y->count));
    return ((x->value > y->value) - (x->value < y->value));
}

static int      *find_n_sorted(occurrence_t *occ, size_t occ_len, size_t n, int (*cmp)(const void *, const void *))
{
    int *solutions;

    if (n > occ_len || !(solutions = malloc(n * sizeof *solutions)))
        return (NULL);
    qsort(occ, occ_len, sizeof *occ, cmp);
    for (size_t i = 0; i < n; i++)
        solutions[i] = occ[i].value;
    return (solutions);
}

int             *find_n_most_common(occurrence_t *occ, size_t occ_len, size_t n)
{
    return (find_n_sorted(occ, occ_len, n, cmp_most));
}

int             *find_n_least_common(occurrence_t *occ, size_t occ_len, size_t n)
{
    return (find_n_sorted(occ, occ_len, n, cmp_least));
}
