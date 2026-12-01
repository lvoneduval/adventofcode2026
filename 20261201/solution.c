#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include "occurrence.h"

char **read_lines(const char *path, size_t *out_count);
void   free_lines(char **lines);

static int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return ((x > y) - (x < y));
}

static int *fill_tab(char **lines, size_t len_lines)
{
    int *tab;

    if (len_lines == 0 || !(tab = malloc(len_lines * sizeof *tab)))
        return (NULL);
    for (size_t i = 0; i < len_lines; i++)
        tab[i] = atoi(lines[i]);
    return (tab);
}

int main(int argc, char **argv)
{
    char         **lines       = NULL;
    size_t        lines_len    = 0;
    int          *tab_id       = NULL;
    occurrence_t *occ          = NULL;
    size_t        occ_len      = 0;
    int          *tab_min_occ  = NULL;
    int          *tab_max_occ  = NULL;
    long long     mult         = 1;
    long long     mult2        = 1;  
    int           ret          = 1;

    if (argc < 2)
    {
        fprintf(stderr, "usage : %s fichier\n", argv[0]);
        return (1);
    }
    if (!(lines = read_lines(argv[1], &lines_len)))
    {
        perror(argv[1]);
        return (1);
    }
    if (!(tab_id = fill_tab(lines, lines_len)))
        goto fin;
    qsort(tab_id, lines_len, sizeof *tab_id, cmp_int);
    if (!(occ = count_sorted_occurrences(tab_id, lines_len, &occ_len)))
        goto fin;
    if (!(tab_max_occ = find_n_most_common(occ, occ_len, 3)))
        goto fin;
    for (size_t i = 0; i < 3; i++)
        mult *= tab_max_occ[i];
    if (!(tab_min_occ = find_n_least_common(occ, occ_len, 3)))
        goto fin;
    for (size_t i = 0; i < 3; i++)
        mult2 *= tab_min_occ[i];
    printf("Solution max = %lld\n", mult);
    printf("Solution min = %lld\n", mult2);
    ret = 0;

fin:
    free(tab_max_occ);
    free(tab_min_occ);
    free(occ);
    free(tab_id);
    free_lines(lines);
    return (ret);
}
