/** @file hanoi.h
 *  @brief Solves 3-tower Hanoi problem with a recursion algorithm.
 */

#ifndef HANOI_H
#define HANOI_H
/** Maximum number of disks. */
#define HANOI_MAX_DISKS 20

/** Pointer to a move function which reports movement of disk.
 *  @param disk Number of disk to move.
 *  @param from Position of rod from which disk is being moved.
 *  @param to Position of rod to which disk is being moved.
 */
typedef void (*hanoi_move)(int disk, char from, char to);

/** Checks whether input pegs of disks and target rod are correct.
 *  @param pegs String of pegs for each disk from the smallest to the biggest.
 *  @param target Target rod where all disks must be placed.
 *  @return 1 if the length of pegs is from 1 to HANOI_MAX_DISKS and each peg/target is either '1', '2' or '3'; or 0, otherwise.
 */
int hanoi_valid(const char *pegs, char target);

/** Solves hanoi problem with recursion algorithm.
 *  @param pegs Writable string of pegs of disks (updated after each disk movement).
 *  @param target Target rod where all disks must be placed.
 *  @param move Function which reports movement of disk.
 *  @return 0 on success, or 1 for invalid arguments, before changing pegs.
 */
int hanoi_solve(char *pegs, char target, hanoi_move move);

#endif
