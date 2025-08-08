#include <stdio.h>
#include "validate.h"
#include "ui.h"

int LOADembark(void) {
    const char *items[] = {
        "Manila to Laguna  (DLSU Manila Campus - South Gate Driveway)",
        "Laguna to Manila  (DLSU Laguna Campus - MRR Building - East Canopy)"
    };
    int choice = ui_menu("Select Embarkation", items, 2, 1);
    while (choice != 1 && choice != 2) {
        ui_warn("Please choose 1 or 2.");
        choice = ui_menu("Select Embarkation", items, 2, 1);
    }
    ui_clear();
    return choice;
}

int LOADprio(void) {
    const char *items[] = {
        "Faculty & ASF (Inter-campus)",
        "Students (Inter-campus / thesis)",
        "Researchers",
        "School Administrators (AC+ / Dir+)",
        "University Fellows",
        "Employees & Students (official business)"
    };
    int choice = ui_menu("Select Priority Group", items, 6, 1);
    while (choice < 1 || choice > 6) {
        ui_warn("Please choose a value from 1 to 6.");
        choice = ui_menu("Select Priority Group", items, 6, 1);
    }
    ui_clear();
    return choice;
}

int LOADdrop(int TRIPNUM) {
    int choice = -1;

    if (TRIPNUM >= 101 && TRIPNUM <= 109) {
        const char *items[] = {
            "Mamplasan Toll Exit",
            "Phase 5, San Jose Village",
            "MRR Building - East Canopy"
        };
        choice = ui_menu("Select Drop-off (Manila → Laguna)", items, 3, 1);
        while (choice < 1 || choice > 3) {
            ui_warn("Please choose 1..3.");
            choice = ui_menu("Select Drop-off (Manila → Laguna)", items, 3, 1);
        }
        ui_clear();
        return choice; /* 1..3 */
    } else if (TRIPNUM >= 150 && TRIPNUM <= 160) {
        const char *items[] = {
            "Petron (along Gil Puyat Avenue)",
            "Gate 4: Gokongwei Gate",
            "Gate 2: North Gate (HSSH)",
            "Gate 1: South Gate (LS Entrance)"
        };
        choice = ui_menu("Select Drop-off (Laguna → Manila)", items, 4, 1);
        while (choice < 1 || choice > 4) {
            ui_warn("Please choose 1..4.");
            choice = ui_menu("Select Drop-off (Laguna → Manila)", items, 4, 1);
        }
        ui_clear();
        return choice + 3; /* 4..7 */
    } else {
        ui_warn("Unknown trip number for drop-off list.");
        return 0;
    }
}
