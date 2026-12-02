#ifndef OCCURRENCE_H
#define OCCURRENCE_H
#include <stddef.h>

typedef struct {
    char    value;
    size_t count;
} occurrence_t;

occurrence_t    *count_sorted_occurrences(const char *tab, size_t *out_len);
int             *find_n_most_common(occurrence_t *occ, size_t occ_len, size_t n);
int             *find_n_least_common(occurrence_t *occ, size_t occ_len, size_t n);
long            occurrence_find(const occurrence_t *occ, size_t occ_len, char value);
int             occurrence_remove_one(occurrence_t *occ, size_t *occ_len, char value);
#endif
