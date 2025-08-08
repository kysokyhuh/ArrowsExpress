#include <stdio.h>
#include "seating.h"
#include "ui.h"

/* Color fallbacks if ui.h doesn't define them */
#ifndef UI_RED
#define UI_RED   ""
#endif
#ifndef UI_GREEN
#define UI_GREEN ""
#endif
#ifndef UI_DIM
#define UI_DIM   ""
#endif
#ifndef UI_RESET
#define UI_RESET ""
#endif

/* Seat marker:
   - idx < count          -> occupied (X)
   - count <= idx < max   -> available (O)
   - idx >= max           -> blocked (X, dim) for normal 13-seat layout
*/
static char seat_mark(int idx, int count, int max) {
    if (idx < count) return 'X';
    if (idx < max)   return 'O';
    return 'B'; /* blocked (beyond allowed capacity) */
}

static void print_cell(char mark) {
    if (mark == 'X')      printf(" " UI_RED   "X" UI_RESET " ");
    else if (mark == 'O') printf(" " UI_GREEN "O" UI_RESET " ");
    else                  printf(" " UI_DIM   "X" UI_RESET " "); /* blocked */
}

static void print_row_border(int cols) {
    printf("+");
    for (int i = 0; i < cols; i++) printf("---+");
    printf("\n");
}

/* Center-ish driver label under the grid */
static void print_driver_label(int cols) {
    int width = cols * 4 + 1; /* rough content width of the grid line */
    int pad   = (width - 10) / 2; /* 10 = len("[ DRIVER ]") */
    if (pad < 0) pad = 0;
    for (int i = 0; i < pad; i++) putchar(' ');
    printf(UI_DIM "[ DRIVER ]" UI_RESET "\n");
}

/* 13-seat layout (3 cols):
   r0: [ 0][ 1][ 2]
   r1: [ 3][ 4][ 5]
   r2: [ 6][ 7][ 8]
   r3: [ 9][10][11]
   r4: [12][B ][B ]   (B = blocked to keep 13-seat rule)
*/
static void draw_normal(int count) {
    const int cols = 3;
    const int max  = 13;
    int idx = 0;

    printf("\n");
    print_row_border(cols);

    for (int r = 0; r < 4; r++) { /* first 4 rows × 3 */
        printf("|");
        for (int c = 0; c < cols; c++, idx++) {
            print_cell(seat_mark(idx, count, max));
            printf("|");
        }
        printf("\n");
        print_row_border(cols);
    }

    /* last row: one real seat + two blocked cells (to keep rectangle) */
    printf("|");
    print_cell(seat_mark(idx, count, max)); /* seat #12 (index 12) */
    idx++;

    for (int c = 1; c < cols; c++) { /* blocked cells */
        print_cell('B');
        printf("|");
    }
    printf("\n");
    print_row_border(cols);

    print_driver_label(cols);
    printf("\n");
}

/* 17-seat layout (4 cols):
   r0: [ 0][ 1][ 2][ 3]
   r1: [ 4][ 5][ 6][ 7]
   r2: [ 8][ 9][10][11]
   r3: [12][13][14][15]
   r4: [16][  ][  ][  ]  (show remaining as available/blocked by count)
*/
static void draw_worst(int count) {
    const int cols = 4;
    const int max  = 17;
    int idx = 0;

    printf("\n");
    print_row_border(cols);

    for (int r = 0; r < 4; r++) {
        printf("|");
        for (int c = 0; c < cols; c++, idx++) {
            print_cell(seat_mark(idx, count, max));
            printf("|");
        }
        printf("\n");
        print_row_border(cols);
    }

    /* last row: only one physical seat (index 16); keep rectangle by
       drawing the remaining cells as available/blocked based on count/max */
    printf("|");
    print_cell(seat_mark(idx, count, max)); /* seat #16 (index 16) */
    idx++;

    for (int c = 1; c < cols; c++, idx++) {
        /* for worst-case, cells beyond max should not happen; protect anyway */
        char m = (idx < max) ? seat_mark(idx, count, max) : 'B';
        print_cell(m);
        printf("|");
    }
    printf("\n");
    print_row_border(cols);

    print_driver_label(cols);
    printf("\n");
}

void NormalSeating(int NumPass) {
    if (NumPass < 0)  NumPass = 0;
    if (NumPass > 13) NumPass = 13; /* enforce normal cap */
    draw_normal(NumPass);
}

void WorstCaseSeating(int NumPass) {
    if (NumPass < 0)  NumPass = 0;
    if (NumPass > 17) NumPass = 17; /* enforce special cap */
    draw_worst(NumPass);
}
