#ifndef MATRIX_H
#define MATRIX_H

enum type
{
    dead = 0,
    alive
};

struct matrix
{
    int w;
    int h;
    char *m;
};

#define C_RED "\033[0;31m"
#define C_BLUE "\033[0;34m"
#define C_CYAN "\033[0;36m"
#define C_YELLOW "\033[1;33m"
#define C_END "\033[m"

void init_size(struct matrix *mat);

struct matrix *matrix_init(int randomize, int interactive);

void matrix_translate(struct matrix *mat, int new_w, int new_h);

void matrix_print(struct matrix *mat);

void matrix_random_fill(struct matrix *mat);
void matrix_interactive_fill(struct matrix *mat);

void matrix_destroy(struct matrix *mat);

#endif /* ! MATRIX_H */
