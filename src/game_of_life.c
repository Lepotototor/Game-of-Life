#define _XOPEN_SOURCE 500

#include "game_of_life.h"

#include <err.h>
#include <malloc.h>
#include <stddef.h>
#include <unistd.h>

#include "matrix.h"

struct matrix *mat = NULL;
int a = 1;

static enum type update_cell(struct matrix *mat, char *new_m, int i, int j)
{
    int nb_alive = 0;

    enum type type = mat->m[i * mat->w + j];

    for (int a = i ? i - 1 : i; a <= i + 1 && a < mat->h; a++)
    {
        for (int b = j ? j - 1 : j; b <= j + 1 && b < mat->w; b++)
        {
            if (a == i && b == j)
                continue;

            if (mat->m[a * mat->w + b] == alive)
                nb_alive++;
            else if (type == alive)
                new_m[a * mat->w + b] = update_cell(mat, new_m, a, b);
        }
    }

    if (type == alive && (nb_alive == 2 || nb_alive == 3))
        return alive;
    else if (type == dead && nb_alive == 3)
        return alive;
    else
        return dead;
}

static void update_mat(struct matrix *mat)
{
    if (mat == NULL)
        return;

    char *new_m = calloc(mat->w * mat->h, sizeof(char));
    if (new_m == NULL)
        return;

    for (int i = 0; i < mat->h; i++)
    {
        for (int j = 0; j < mat->w; j++)
        {
            enum type type = mat->m[i * mat->w + j];

            // update only if alive, neigbor dead check in update
            if (type == alive)
                new_m[i * mat->w + j] = update_cell(mat, new_m, i, j);
        }
    }

    free(mat->m);
    mat->m = new_m;
}

void game(int randomize, int interactive)
{
    if (mat == NULL)
    {
        mat = matrix_init(randomize, interactive);
        if (mat == NULL)
        {
            errx(1, "malloc: ");
            return;
        }
    }

    matrix_print(mat);
    update_mat(mat);

    usleep(200000);
}
