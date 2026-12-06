#include "hanoi.h"
#include <string.h>
#include <check.h>

static char board[HANOI_MAX_DISKS + 1];
static int moves;

static void
check_move(int disk, char from, char to)
{
    ck_assert(disk > 0 && (size_t) disk <= strlen(board));
    ck_assert_int_eq(board[disk - 1], from);
    ck_assert(to >= '1' && to <= '3');
    ck_assert_int_ne(from, to);
    for (int i = 0; i < disk - 1; i++) {
        ck_assert_int_ne(board[i], from);
        ck_assert_int_ne(board[i], to);
    }
    board[disk - 1] = to;
    moves++;
}

static void
check_solution(const char *start, char target, int steps)
{
    char pegs[HANOI_MAX_DISKS + 1];
    ck_assert(strlen(start) <= HANOI_MAX_DISKS);
    strcpy(pegs, start);
    strcpy(board, start);
    moves = 0;
    ck_assert_int_eq(hanoi_solve(pegs, target, check_move), 0);
    ck_assert_int_eq(moves, steps);
    for (size_t i = 0; i < strlen(start); i++) {
        ck_assert_int_eq(pegs[i], target);
        ck_assert_int_eq(board[i], target);
    }
    ck_assert_int_eq(pegs[strlen(start)], '\0');
    ck_assert_int_eq(board[strlen(start)], '\0');
}

START_TEST(solve_tower)
{
    check_solution("1111", '3', 15);
    check_solution("222", '2', 0);
    check_solution("11111111111111111111", '1', 0);
    check_solution("2", '1', 1);
}
END_TEST

START_TEST(solve_mixed)
{
    check_solution("213", '3', 2);
    check_solution("211", '3', 7);
}
END_TEST

START_TEST(invalid_input)
{
    ck_assert_int_eq(hanoi_valid("111111111111111111111", '1'), 0);
    char pegs[] = "12X";
    strcpy(board, pegs);
    moves = 0;
    ck_assert_int_eq(hanoi_solve(pegs, '3', check_move), 1);
    ck_assert_int_eq(moves, 0);
    ck_assert_str_eq(pegs, "12X");
    ck_assert_int_eq(hanoi_valid("", '1'), 0);
    ck_assert_int_eq(hanoi_valid("123", '4'), 0);
}
END_TEST

int
main(void)
{
    Suite *suite = suite_create("hanoi");
    TCase *tests = tcase_create("moves");
    tcase_add_test(tests, solve_tower);
    tcase_add_test(tests, solve_mixed);
    tcase_add_test(tests, invalid_input);
    suite_add_tcase(suite, tests);
    SRunner *runner = srunner_create(suite);
    srunner_run_all(runner, CK_NORMAL);
    int failed = srunner_ntests_failed(runner);
    srunner_free(runner);
    return failed != 0;
}
