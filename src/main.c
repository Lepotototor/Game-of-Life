#include <ncurses.h>
#include <string.h>

#include "game_of_life.h"

static void check_args(int argc, char **argv, int *randomize, int *interactive)
{
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-r") == 0 || strcmp(argv[i], "--randomize") == 0)
            *randomize = 1;
        else if (strcmp(argv[i], "-i") == 0
                 || strcmp(argv[i], "--interactive") == 0)
            *interactive = 1;
    }
}

int main(int argc, char **argv)
{
    initscr(); // Démarre ncurses
    start_color(); // Active les couleurs

    int randomize = 0;
    int interactive = 0;
    check_args(argc, argv, &randomize, &interactive);

    if (randomize == 0 && interactive == 0)
        randomize = 1;

    while (1)
        game(randomize, interactive);

    endwin(); // Restaure le terminal
    return 0;
}
