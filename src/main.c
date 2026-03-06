#define _XOPEN_SOURCE 500

#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#include "game_of_life.h"

static void check_args(int argc, char **argv, int *randomize, int *interactive)
{
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-r") == 0 || strcmp(argv[i], "--randomize") == 0)
        {
            *randomize = 1;
        }
        else if (strcmp(argv[i], "-i") == 0
                 || strcmp(argv[i], "--interactive") == 0)
        {
            *interactive = 1;
        }
    }
}

static void configure_shell(void)
{
    // Remove echo and canonical mode of the terminal
    struct termios raw;
    tcgetattr(0, &raw);
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(0, TCSAFLUSH, &raw);

    // Enter Alternate screen
    printf("\033[?1049h");

    // Hide cursor
    printf("\033[?25l");

    fflush(stdout);
}

int main(int argc, char **argv)
{
    int randomize = 0;
    int interactive = 0;
    check_args(argc, argv, &randomize, &interactive);

    if (randomize == 0 && interactive == 0)
        randomize = 1;

    configure_shell();

    game(randomize, interactive);
    for (;;)
    {
        game(randomize, interactive);
        usleep(200000);
    }

    // Exit Alternate screen
    printf("\033[?1049l");

    // Reset Colors
    printf("\x1b[0m");

    return 0;
}
