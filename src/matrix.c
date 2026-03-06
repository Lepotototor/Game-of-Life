#include "matrix.h"

#include <malloc.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define GET_COLOR(C) C == dead ? C_BLACK : C_YELLOW

int x = 0;
int y = 0;

void init_size(struct matrix *mat)
{
    struct winsize window;
    if (ioctl(1, TIOCGWINSZ, &window) == -1)
    {
        fprintf(stderr, "Can't get window size\n");
        return;
    }

    int new_w = window.ws_col;
    int new_h = window.ws_row * 2;

    if (new_w == mat->w && new_h == mat->h)
        return;
    else
    {
        matrix_translate(mat, new_w, new_h);
    }
}

void matrix_translate(struct matrix *mat, int new_w, int new_h)
{
    if (mat == NULL)
    {
        return;
    }
    else if (mat->m == NULL)
    {
        mat->w = new_w;
        mat->h = new_h;
        return;
    }

    char *new_m = calloc(new_w * new_h, sizeof(char));
    if (new_m == NULL)
        return;

    for (int i = 0; i < new_h && i < mat->h; i += 2)
    {
        for (int j = 0; j < new_w && j < mat->w; j++)
        {
            new_m[i * new_w + j] = mat->m[i * mat->w + j];
        }
    }

    mat->w = new_w;
    mat->h = new_h;
    free(mat->m);
    mat->m = new_m;
}

struct matrix *matrix_init(int randomize, int interactive)
{
    struct matrix *mat = malloc(sizeof(struct matrix));
    if (mat == NULL)
        return NULL;

    mat->w = 0;
    mat->h = 0;
    mat->m = NULL;

    init_size(mat);

    mat->m = calloc(mat->w * mat->h, sizeof(char));
    if (mat->m == NULL)
    {
        free(mat);
        return NULL;
    }

    if (randomize)
    {
        matrix_random_fill(mat);
    }

    matrix_print(mat);

    if (interactive)
    {
        matrix_interactive_fill(mat);
    }

    // User input will not be valid anymore
    x = -1;
    y = -1;

    return mat;
}

void matrix_print(struct matrix *mat)
{
    if (mat == NULL)
        return;

    init_size(mat);

    for (int i = 0; i < mat->h; i += 2)
    {
        for (int j = 0; j < mat->w; j++)
        {
            char up = mat->m[i * mat->w + j];
            char down = mat->m[(i + 1) * mat->w + j];

            const char *back = GET_COLOR(down);
            const char *fore = GET_COLOR(up);

            printf("%s%s%s%s▀", BACKGROUND, back, FOREGROUND, fore);
        }
    }

    fflush(stdout);
}

void matrix_random_fill(struct matrix *mat)
{
    srand(time(NULL));

    int nb_cases = mat->w * mat->h;
    int s = nb_cases / 10;
    int e = nb_cases / 5;
    int nb_fill = rand() % (e - s + 1) + s;

    for (; nb_fill > 0; nb_fill--)
    {
        int i = rand() % mat->h;
        int j = rand() % mat->w;
        mat->m[i * mat->w + j] = alive;
    }
}

void matrix_destroy(struct matrix *mat)
{
    if (mat == NULL)
        return;

    free(mat->m);
    free(mat);
}

void matrix_interactive_fill(struct matrix *mat)
{
    (void)mat;
}
/*
void matrix_interactive_fill(struct matrix *mat)
{
    cbreak(); // Immediate read
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION,
              NULL); // enable mouse click
    noecho(); // no print of keys
    keypad(stdscr, TRUE); // enable special keys, useful for keys

    int ch;
    while ((ch = getch()) != 'q')
    {
        if (ch == ' ')
        {
            enum type type = mat->m[x * mat->w + y];
            mat->m[x * mat->w + y] = type == dead ? alive : dead;
        }
        else if (ch == 'h' || ch == KEY_LEFT)
        {
            y = y > 0 ? y - 1 : mat->w - 1;
        }
        else if (ch == 'l' || ch == KEY_RIGHT)
        {
            y = y < mat->w - 1 ? y + 1 : 0;
        }
        else if (ch == 'k' || ch == KEY_UP)
        {
            x = x > 0 ? x - 1 : mat->h - 1;
        }
        else if (ch == 'j' || ch == KEY_DOWN)
        {
            x = x < mat->h - 1 ? x + 1 : 0;
        }
        // Get mouse events
        else if (ch == KEY_MOUSE)
        {
            MEVENT event;
            if (getmouse(&event) == OK)
            {
                x = event.y;
                y = event.x / 2;
                enum type type = mat->m[x * mat->w + y];
                mat->m[x * mat->w + y] = type == dead ? alive : dead;
            }
        }
        // if the key is enter or escape
        else if (ch == 10 || ch == 27)
            break;

        matrix_print(mat);
    }
}
*/
