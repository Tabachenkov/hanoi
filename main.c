#define _POSIX_C_SOURCE 200809L
#include "hanoi.h"
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <libintl.h>
#include <locale.h>
#include <errno.h>
#include <limits.h>
#include <time.h>

static struct timespec delay = {0, 250000000};
static int disks, height[3] = {0};

static void
finish_frame(void)
{
    printf("\033[%d;1H", disks + 2);
    fflush(stdout);
}

static void
paint_disk(int disk, char peg, int erase)
{
    int level;
    if (erase) {
        level = --height[peg - '1'];
    } else {
        level = height[peg - '1']++;
    }
    printf("\033[%d;%dH", disks - level, (2 * (peg - '1') + 1) * disks - disk + 1);
    for (int x = 1 - disk; x < disk; x++) {
        if (x == 0) {
            putchar(erase ? '|' : '=');
        } else {
            putchar(erase ? ' ' : '=');
        }
    }
}

static void
draw_towers(const char *pegs)
{
    disks = (int) strlen(pegs);
    fputs("\033[2J", stdout);
    for (char peg = '1'; peg <= '3'; peg++) {
        for (int row = 1; row <= disks; row++) {
            printf("\033[%d;%dH|", row, (2 * (peg - '1') + 1) * disks);
        }
        printf("\033[%d;%dH%c", disks + 1, (2 * (peg - '1') + 1) * disks, peg);
    }
    for (int disk = disks; disk > 0; disk--) {
        paint_disk(disk, pegs[disk - 1], 0);
    }
    finish_frame();
}

static void
print_move(int disk, char from, char to)
{
    printf(gettext("Disk %d: %c -> %c\n"), disk, from, to);
}

static void
animate_move(int disk, char from, char to)
{
    nanosleep(&delay, NULL);
    paint_disk(disk, from, 1);
    paint_disk(disk, to, 0);
    finish_frame();
}

int
main(int argc, char *argv[])
{
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");
    bindtextdomain("hanoi", LOCALEDIR);
    textdomain("hanoi");
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        puts(gettext("Usage: hanoi [-a] [-t SEC] PEGS TARGET\n"
                     "Moves all disks from pegs to target rod\n"
                     "Enter rod numbers (1,2,3) per each disk from the smallest to the biggest (number of disks is "
                     "from 1 to 20) within PEGS string\n\n"
                     "  -a        animates rods and disks and their moves\n"
                     "  -t SEC    moves' delay duration (in seconds, default: 0.25)\n"
                     "  --help    reports this help\n"
                     "  --version shows the version\n\n"
                     "Example: hanoi -a 213 3"));
        return 0;
    }
    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        puts("hanoi " PACKAGE_VERSION);
        return 0;
    }
    int animate = 0, opt;
    while ((opt = getopt(argc, argv, "+at:")) != -1) {
        animate = 1;
        if (opt == 't') {
            char *end;
            errno = 0;
            float seconds = strtof(optarg, &end);
            if (errno == ERANGE) {
                fprintf(stderr, "%s\n", gettext("You must provide SEC value which belongs to float range"));
                return 1;
            }
            if (end == optarg || *end || !(seconds >= 0 && seconds < LONG_MAX)) {
                fprintf(stderr, "%s\n", gettext("You must provide nonnegative float value of SEC"));
                return 1;
            }
            delay.tv_sec = (long) seconds;
            delay.tv_nsec = (long) ((seconds - (float) delay.tv_sec) * 1e9);
        } else if (opt != 'a') {
            fprintf(stderr, "%s\n", gettext("Wrong options. See --help."));
            return 1;
        }
    }
    argv += optind - 1;
    argc -= optind - 1;
    if (argc != 3 || strlen(argv[2]) != 1 || !hanoi_valid(argv[1], argv[2][0])) {
        fprintf(
            stderr, "%s\n",
            gettext("Expected from 1 to 20 pegs numbers (1,2,3) and target rod number (also 1,2 or 3). See --help."));
        return 1;
    }
    if (animate) {
        draw_towers(argv[1]);
    }
    return hanoi_solve(argv[1], argv[2][0], animate ? animate_move : print_move);
}
