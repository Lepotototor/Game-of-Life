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

// \x1b[38;2;r;g;b;m
#define C_RED "209;17;73;m"
#define C_CYAN "26;143227;m"
#define C_YELLOW "230;194;41;m"
#define C_BLACK "81;52;77;m"
#define C_END "\033[m"

#define FOREGROUND "\x1b[38;2;"
#define BACKGROUND "\x1b[48;2;"

void init_size(struct matrix *mat);

struct matrix *matrix_init(int randomize, int interactive);

void matrix_translate(struct matrix *mat, int new_w, int new_h);

void matrix_print(struct matrix *mat);

void matrix_random_fill(struct matrix *mat);
void matrix_interactive_fill(struct matrix *mat);

void matrix_destroy(struct matrix *mat);

#endif /* ! MATRIX_H */
