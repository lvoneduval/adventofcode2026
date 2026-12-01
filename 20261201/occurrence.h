#ifndef OCCURRENCE_H
#define OCCURRENCE_H
#include <stddef.h>

typedef struct {
    int    value;
    size_t count;
} occurrence_t;

occurrence_t    *count_sorted_occurrences(const int *tab, size_t len, size_t *out_len);
int             *find_n_most_common(occurrence_t *occ, size_t occ_len, size_t n);
int             *find_n_least_common(occurrence_t *occ, size_t occ_len, size_t n);
#endif
