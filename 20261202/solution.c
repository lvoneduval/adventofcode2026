#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "occurrence.h"


char **read_lines(const char *path, size_t *out_count);
void   free_lines(char **lines);

int solve(char *patern, char *prog)
{
    size_t len  = strlen(prog);
    int len_p = (int)strlen(patern);
    int dist    = 0;
    int index   = 0;
    int curr    = 0;
    char c;
    for (size_t i = 0; i < len; i++)
    {
        curr = index;
        c = *prog;
        prog++;
        index = (int)(strchr(patern, c) - patern);
        int incr = (index + len_p - curr) % len_p;
        dist += (incr) ? incr : 6 ;
    }
    return (dist);
}

static int step(const char *patern, int len_p, int from, char to)
{
    int index = (int)(strchr(patern, to) - patern);
    int incr  = (index + len_p - from) % len_p;

    return (incr ? incr : len_p);
}

static int cmp_char(const void *a, const void *b)
{
    unsigned char x = *(const unsigned char *)a;
    unsigned char y = *(const unsigned char *)b;

    return ((x > y) - (x < y));
}

/* Partie 2 : réordonne les instructions pour maximiser la distance.
   À chaque étape, on prend la couleur encore disponible la plus éloignée.
   Si out_path n'est pas NULL, y écrit le chemin choisi (il doit pouvoir
   contenir strlen(prog) + 1 caractères).
   Renvoie -1 en cas d'erreur d'allocation. */
int solve_best(const char *patern, const char *prog, char *out_path)
{
    size_t        len   = strlen(prog);
    int           len_p = (int)strlen(patern);
    char         *copy;
    occurrence_t *occ;
    size_t        occ_len;
    int           dist  = 0;
    int           curr  = 0;         
    size_t        k     = 0;          

    if (!(copy = malloc(len + 1)))
        return (-1);
    memcpy(copy, prog, len + 1);
    qsort(copy, len, 1, cmp_char); 
    occ = count_sorted_occurrences(copy, &occ_len);
    free(copy);
    if (out_path)
        out_path[0] = '\0';
    if (!occ)
        return (len == 0 ? 0 : -1);
    while (occ_len > 0)
    {
        size_t best   = 0;
        int    best_d = 0;

        for (size_t i = 0; i < occ_len; i++)
        {
            int d = step(patern, len_p, curr, occ[i].value);
            if (d > best_d)
            {
                best_d = d;
                best   = i;
            }
        }
        char c = occ[best].value;
        dist += best_d;
        curr  = (int)(strchr(patern, c) - patern);
        if (out_path)
            out_path[k++] = c;
        occurrence_remove_one(occ, &occ_len, c);
    }
    if (out_path)
        out_path[k] = '\0';
    free(occ);
    return (dist);
}

/* Affiche le chemin en version compacte : "rrrvv" -> "r x3, v x2" */
static void print_compact(const char *path)
{
    size_t i = 0;

    while (path[i])
    {
        size_t n = 1;
        while (path[i + n] == path[i])
            n++;
        printf("%s%c x%zu", i ? ", " : "", path[i], n);
        i += n;
    }
    printf("\n");
}

int main(int argc, char **argv)
{
    char            *patern         = "roygbv";
    char            **lines         = NULL;
    char            *path           = NULL;
    size_t          lines_len       = 0;
    int             distance        = 1;
    int             ret             = 1;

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
    distance = solve(patern, lines[0]);
    printf("Partie 1 = %d\n", distance);
    if (!(path = malloc(strlen(lines[0]) + 1))
        || (distance = solve_best(patern, lines[0], path)) < 0)
        fprintf(stderr, "erreur d'allocation\n");
    else
    {
        printf("Partie 2 = %d\n", distance);
        printf("Chemin   = %s\n", path);
        printf("Résumé   = ");
        print_compact(path);
        ret = 0;
    }
    free(path);
    free_lines(lines);
    return (ret);
}
