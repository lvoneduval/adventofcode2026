#define _POSIX_C_SOURCE 200809L  
#include                <stdio.h>
#include                <stdlib.h>

void free_lines(char **lines)
{
    if (!lines)
        return;
    for (size_t i = 0; lines[i]; i++)
        free(lines[i]);
    free(lines);
}

char **read_lines(const char *path, size_t *out_count)
{
    FILE *f = fopen(path, "r");
    if (!f)
        return NULL;

    size_t count = 0, cap = 16;
    char **lines = malloc(cap * sizeof *lines);
    if (!lines) {
        fclose(f);
        return NULL;
    }
    lines[0] = NULL;
    char *line = NULL;      /* getline alloue et agrandit ce buffer lui-même */
    size_t size = 0;
    ssize_t len;

    while ((len = getline(&line, &size, f)) != -1) {
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
            line[--len] = '\0';

        if (count + 1 >= cap) {                 /* +1 pour le NULL final */
            char **tmp = realloc(lines, cap * 2 * sizeof *lines);
            if (!tmp)
                goto erreur;
            lines = tmp;
            cap *= 2;
        }
        lines[count++] = line;  /* on garde le buffer de getline tel quel */
        lines[count] = NULL;
        line = NULL;            /* getline en allouera un nouveau */
        size = 0;
    }
    if (ferror(f))
        goto erreur;

    free(line);
    fclose(f);
    if (out_count)
        *out_count = count;
    return lines;

erreur:
    free(line);
    free_lines(lines);
    fclose(f);
    return NULL;
}
