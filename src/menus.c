// src/menus.c
#include <stdio.h>
#include <stdlib.h>
#include "menus.h"
#include "types.h"
#include "ui.h"

/* ---------- helpers ---------- */

static void print_trip_table(const char (*TRN)[6], const char (*ETD)[9], int n) {
    ui_hr();
    printf(" %-8s  %-9s\n", "Trip", "ETD");
    ui_hr();
    for (int i = 0; i < n; i++) {
        printf(" %-8s  %-9s\n", TRN[i], ETD[i]);
    }
    ui_hr();
}

static void print_drop_table(const char *label, const char *const *items, int n) {
    ui_box(label);
    for (int i = 0; i < n; i++) {
        printf("  [%d] %s\n", i + 1, items[i]);
    }
    ui_hr();
}

/* ---------- required API ---------- */

/*
 * Routes() – compact route chooser
 * Returns: 1 = Manila→Laguna, 2 = Laguna→Manila
 * NOTE: This intentionally does NOT clear the screen or print big banners;
 * the caller (e.g., app.c via ui_title) handles that to avoid double headers.
 */
int Routes(void) {
    int choice = -1, c;
    const char *items[] = { "Manila to Laguna", "Laguna to Manila" };

    printf("\n");
    ui_hr();
    printf(UI_BOLD "SHUTTLE LIST" UI_RESET "\n");
    ui_hr();
    for (int i = 0; i < 2; i++) {
        printf("  [%d] %s\n", i + 1, items[i]);
    }
    ui_hr();
    printf("Enter your choice: ");
    if (scanf("%d", &choice) != 1) choice = -1;
    while ((c = getchar()) != '\n' && c != EOF) {}

    while (choice != 1 && choice != 2) {
        ui_warn("Please enter 1 or 2.");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) choice = -1;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    return choice;
}

/* Manila → Laguna trips */
void TRIPm2l(void) {
    static const char TRN[][6] = {
        "AE101","AE102","AE103","AE104","AE105","AE106","AE107","AE108","AE109"
    };
    static const char ETD[][9] = {
        "06:00 am","07:30 am","09:30 am","11:00 am","01:00 pm",
        "02:30 pm","03:30 pm","05:00 pm","06:15 pm"
    };
    print_trip_table(TRN, ETD, 9);
}

/* Laguna → Manila trips */
void TRIPl2m(void) {
    static const char TRN[][6] = {
        "AE150","AE151","AE152","AE153","AE154","AE155","AE156","AE157","AE158","AE159","AE160"
    };
    static const char ETD[][9] = {
        "05:30 am","05:45 am","07:00 am","07:30 am","09:00 am",
        "11:00 am","01:00 pm","02:30 pm","03:30 pm","05:00 pm","06:15 pm"
    };
    print_trip_table(TRN, ETD, 11);
}

/*
 * Schedules() – ask route, then show the table for that route.
 * No extra banners here; app.c wraps it with ui_title already.
 */
void Schedules(void) {
    int choice = Routes();
    printf("\n");
    if (choice == 1) {
        ui_subtitle("Manila → Laguna");
        TRIPm2l();
    } else {
        ui_subtitle("Laguna → Manila");
        TRIPl2m();
    }
}

/* Manila → Laguna drop-offs */
void DROPm2l(void) {
    static const char *const items[] = {
        "Mamplasan Toll Exit",
        "Phase 5, San Jose Village",
        "MRR Building - East Canopy"
    };
    print_drop_table("Drop-off Points (via Mamplasan Exit)", items, 3);
}

/* Laguna → Manila drop-offs (via Estrada) */
void DROPl2m(void) {
    static const char *const items[] = {
        "Petron (along Gil Puyat Avenue)",
        "Gate 4: Gokongwei Gate",
        "Gate 2: North Gate (HSSH)",
        "Gate 1: South Gate (LS Entrance)"
    };
    print_drop_table("Drop-off Points (via Estrada)", items, 4);
}

/*
 * DropOffPoints() – ask route, then show drop-off list for that route.
 */
void DropOffPoints(void) {
    int choice = Routes();
    printf("\n");
    if (choice == 1) DROPm2l();
    else             DROPl2m();
}

/*
 * PriorityGroups() – short, non-wrapping labels; single header
 */
void PriorityGroups(void) {
    ui_box("Priority Groups");
    printf("  [1] Faculty & ASF (Inter-campus)\n");
    printf("  [2] Students (Inter-campus / thesis)\n");
    printf("  [3] Researchers\n");
    printf("  [4] School Admins (AC+ / Dir+)\n");
    printf("  [5] University Fellows\n");
    printf("  [6] Employees & Students (official business)\n");
    ui_hr();
}

/*
 * Header() – used by input screens; keep the same name but make it clean.
 */
void Header(void) {
    ui_title("Encode Information");
}
