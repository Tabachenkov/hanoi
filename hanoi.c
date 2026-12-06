#include "hanoi.h"
#include <string.h>

int
hanoi_valid(const char *pegs, char target)
{
    if (!pegs || !pegs[0]) {
        return 0;
    }
    if (target < '1' || target > '3') {
        return 0;
    }
    size_t len = strlen(pegs);
    if (len > HANOI_MAX_DISKS) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        if (pegs[i] < '1' || pegs[i] > '3') {
            return 0;
        }
    }
    return 1;
}

static void
solve(char *pegs, size_t n, int target, hanoi_move move)
{
    if (n == 0) {
        return;
    }
    int from = pegs[n - 1] - '0';
    if (from != target) {
        int buf = 6 - from - target;
        solve(pegs, n - 1, buf, move);
        pegs[n - 1] = (char) ('0' + target);
        move((int) n, (char) ('0' + from), pegs[n - 1]);
    }
    solve(pegs, n - 1, target, move);
}

int
hanoi_solve(char *pegs, char target, hanoi_move move)
{
    if (!move || !hanoi_valid(pegs, target)) {
        return 1;
    }
    solve(pegs, strlen(pegs), target - '0', move);
    return 0;
}
