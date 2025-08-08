#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "trips.h"
#include "seating.h"
#include "io.h"
#include "types.h"
#include "ui.h"

static void build_count_filename(char *out, size_t n, int TripNum, int dd, int mm, int yyyy) {
    snprintf(out, n, "data/C-AE%d-%d-%d-%d.txt", TripNum, dd, mm, yyyy);
}

int ActualPassengerCount(int TripNum, int dd, int mm, int yyyy) {
    char fname[64]; build_count_filename(fname, sizeof(fname), TripNum, dd, mm, yyyy);
    FILE *f = fopen(fname, "r");
    if (!f) return 0;
    int count = 0;
    if (fscanf(f, "%d", &count) != 1) count = 0;
    fclose(f);
    return count;
}

/* increments and returns new count; returns 17 sentinel if already 16 (full) */
int TripPassengerCounter(int TripNum, int dd, int mm, int yyyy) {
    char fname[64]; build_count_filename(fname, sizeof(fname), TripNum, dd, mm, yyyy);
    FILE *f = fopen(fname, "r");
    int count = 0;
    if (f) { if (fscanf(f, "%d", &count) != 1) count = 0; fclose(f); }
    if (count >= 16) return 17; /* full */
    count++;
    f = fopen(fname, "w");
    if (!f) { perror("open count file"); return count; }
    fprintf(f, "%d", count);
    fclose(f);
    return count;
}

/* ---------- Seating / Count screen ---------- */
void PassengerCountTripNum(void) {
    int d,m,y,trip;

    ui_box("View Passenger Count + Seating");
    ui_note("Enter date as dd-mm-yyyy.");
    if (scanf("%d%*c%d%*c%d", &d, &m, &y) != 3) {
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        ui_warn("Invalid date.");
        return;
    }
    int c; while ((c = getchar()) != '\n' && c != EOF) {}

    if (!ui_prompt_int("Enter trip number AE", &trip)) {
        ui_warn("Invalid trip number.");
        return;
    }

    printf("\n");
    int actual = ActualPassengerCount(trip, d, m, y);
    ui_subtitle("Summary");
    printf("Total passengers in AE%d on %02d-%02d-%04d: %d\n", trip, d, m, y, actual);
    printf("OCCUPIED = " UI_RED "X" UI_RESET "    AVAILABLE = " UI_GREEN "O" UI_RESET "\n\n");

    if (actual <= 13) NormalSeating(actual);
    else              WorstCaseSeating(actual);
}

/* ---------- Search screen ---------- */
void SearchPassenger(int NUMofPASS, const int TripNum[], const int EmbPoint[],
                     const char First[][30], const char Last[][30],
                     const int IDnum[], const int Prio[], const int DropOff[]) {
    char target[30];

    ui_box("Search Passenger (by last name)");
    ui_prompt_str("Last name: ", target, (int)sizeof(target));

    int found = 0;
    ui_hr();
    for (int i=0; i<NUMofPASS; i++) {
        if (strcmp(Last[i], target) == 0) {
            found = 1;
            printf(UI_BOLD "AE%d" UI_RESET "  | ", TripNum[i]);
            printf("%s %s  |  ID: %d  |  ", First[i], Last[i], IDnum[i]);
            printf("P%d  |  Drop %d  |  ", Prio[i], DropOff[i]);
            if (EmbPoint[i] == 1) printf("Manila→Laguna\n");
            else                  printf("Laguna→Manila\n");
        }
    }
    if (!found) { ui_warn("No passenger matched that last name."); }
    ui_hr();
}

/* small helper for printing drop names neatly */
static void print_drop_name(int n) {
    switch (n) {
        case 1: printf("Mamplasan Toll Exit"); break;
        case 2: printf("Phase 5, San Jose Village"); break;
        case 3: printf("MRR East Canopy"); break;
        case 4: printf("Petron (Gil Puyat)"); break;
        case 5: printf("Gate 4: Gokongwei"); break;
        case 6: printf("Gate 2 (HSSH)"); break;
        case 7: printf("Gate 1 (LS)"); break;
        default: printf("N/A");
    }
}

/* ---------- Passenger info (sorted by priority) ---------- */
void ViewPassengerInfo(int NUMofPASS, const int TripNum[], const int EmbPoint[],
                       const char First[][30], const char Last[][30],
                       const int IDnum[], const int Prio[], const int DropOff[]) {
    int target;

    ui_box("View Passenger Info (sorted by priority)");
    if (!ui_prompt_int("Enter trip number AE", &target)) {
        ui_warn("Invalid trip number.");
        return;
    }

    printf("\n");
    for (int p=1; p<=6; p++) {
        int any = 0;
        for (int i=0; i<NUMofPASS; i++) {
            if (TripNum[i]==target && Prio[i]==p) {
                if (!any) {
                    printf(UI_BOLD "Priority %d" UI_RESET "\n", p);
                    ui_hr();
                    any = 1;
                }
                printf("%-15s %-15s  ID:%-8d  Drop: ", First[i], Last[i], IDnum[i]);
                print_drop_name(DropOff[i]); printf("  |  ");
                if (EmbPoint[i]==1) printf("MNL→LAG\n"); else printf("LAG→MNL\n");
            }
        }
        if (any) printf("\n");
    }
}

/* ---------- Drop-off counts per trip ---------- */
void DropOffPointCheck(int NUMofPASS, const int TripNum[], const int DropOff[]) {
    int target;
    ui_box("Drop-off Counts (per trip)");
    ui_note("Valid ranges: AE101–AE109  or  AE150–AE160");
    if (!ui_prompt_int("Enter trip number AE", &target)) {
        ui_warn("Invalid trip number.");
        return;
    }

    int cnt[8]={0};
    for (int i=0; i<NUMofPASS; i++) if (TripNum[i]==target) {
        int d = DropOff[i];
        if (d>=1 && d<=7) cnt[d]++;
    }

    printf("\n");
    if (target>=101 && target<=109) {
        printf("Mamplasan Toll Exit:           %d\n", cnt[1]);
        printf("Phase 5, San Jose Village:     %d\n", cnt[2]);
        printf("MRR East Canopy:               %d\n", cnt[3]);
    } else if (target>=150 && target<=160) {
        printf("Petron (Gil Puyat):            %d\n", cnt[4]);
        printf("Gate 4:                        %d\n", cnt[5]);
        printf("Gate 2 (HSSH):                 %d\n", cnt[6]);
        printf("Gate 1 (LS):                   %d\n", cnt[7]);
    } else {
        ui_warn("Unknown trip. Use AE101–AE109 or AE150–AE160.");
    }
}
