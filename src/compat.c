// src/compat.c
#include <stdio.h>
#include "ui.h"
#include "menus.h"     // TRIPm2l / TRIPl2m
#include "validate.h"  // LOADembark / LOADprio / LOADdrop

/* Reintroduce the legacy wrappers expected by app.c */

void GetCurrentDate(int *dd, int *mm, int *yyyy) {
    int d, m, y, c;
    do {
        ui_box("Enter Current Date");
        ui_note("Format: dd-mm-yyyy");
        printf("Date: ");
        if (scanf("%d%*c%d%*c%d", &d, &m, &y) != 3) {
            ui_warn("Invalid date. Try again.");
        }
        while ((c = getchar()) != '\n' && c != EOF) {}
    } while (d < 1 || d > 31 || m < 1 || m > 12);
    *dd = d; *mm = m; *yyyy = y;
    ui_clear();
}

int GetEmbarkation(void) {
    return LOADembark();            // 1 or 2
}

int GetTripNo(int embark) {
    int trip, c;
    ui_box("Select Trip Number");
    if (embark == 1) {
        ui_subtitle("Manila → Laguna");
        TRIPm2l();
        printf("\nAE");
        while (scanf("%d", &trip) != 1 || trip < 101 || trip > 109) {
            while ((c = getchar()) != '\n' && c != EOF) {}
            ui_warn("Enter a valid AE101–AE109 number.");
            printf("AE");
        }
    } else {
        ui_subtitle("Laguna → Manila");
        TRIPl2m();
        printf("\nAE");
        while (scanf("%d", &trip) != 1 || trip < 150 || trip > 160) {
            while ((c = getchar()) != '\n' && c != EOF) {}
            ui_warn("Enter a valid AE150–AE160 number.");
            printf("AE");
        }
    }
    while ((c = getchar()) != '\n' && c != EOF) {}
    ui_clear();
    return trip;
}

int GetPriority(void) {
    return LOADprio();               // 1..6
}

int GetDropOffPoint(int embark) {
    // Keep legacy encoding: MNL→LAG: 1..3; LAG→MNL: 4..7
    if (embark == 1) {
        const char *items[] = {
            "Mamplasan Toll Exit",
            "Phase 5, San Jose Village",
            "MRR Building - East Canopy"
        };
        int ch = ui_menu("Select Drop-off (Manila → Laguna)", items, 3, 1);
        while (ch < 1 || ch > 3) ch = ui_menu("Select Drop-off (Manila → Laguna)", items, 3, 1);
        ui_clear();
        return ch;
    } else {
        const char *items[] = {
            "Petron (along Gil Puyat Avenue)",
            "Gate 4: Gokongwei Gate",
            "Gate 2: North Gate (HSSH)",
            "Gate 1: South Gate (LS Entrance)"
        };
        int ch = ui_menu("Select Drop-off (Laguna → Manila)", items, 4, 1);
        while (ch < 1 || ch > 4) ch = ui_menu("Select Drop-off (Laguna → Manila)", items, 4, 1);
        ui_clear();
        return ch + 3;
    }
}

int GetIDNumber(void) {
    int id;
    while (!ui_prompt_int("ID Number: ", &id)) {
        ui_warn("Please enter a valid numeric ID.");
    }
    return id;
}
