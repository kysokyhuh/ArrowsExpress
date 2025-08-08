#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io.h"
#include "types.h"
#include "ui.h"

void DisplayContent(const char *FILENAME) {
    FILE *f = fopen(FILENAME, "r");
    if (!f) { ui_warn("No data for this trip file."); return; }
    char buf[512];
    ui_hr();
    while (fgets(buf, sizeof(buf), f)) {
        printf("  %s", buf);
    }
    ui_hr();
    fclose(f);
}

void ViewRecentTrips(void) {
    char path[128];
    int dd, mm, yyyy;

    ui_title("Recent Trips");
    ui_box("View Recent Trips by Date");

    ui_note("Example: 05-06-2022");
    if (scanf("%d%*c%d%*c%d", &dd, &mm, &yyyy) != 3) {
        ui_warn("Invalid date.");
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        return;
    }
    int c; while ((c = getchar()) != '\n' && c != EOF) {}

    snprintf(path, sizeof(path), "data/TRIP-%d-%d-%d.txt", dd, mm, yyyy);

    printf("\n");
    ui_subtitle("Trip File");
    ui_info(path);
    DisplayContent(path);
}
