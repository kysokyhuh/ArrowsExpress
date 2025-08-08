#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "app.h"
#include "menus.h"
#include "trips.h"
#include "io.h"
#include "validate.h"
#include "types.h"
#include "ui.h"

static int main_menu(void) {
    const char *items[] = {
        "View Menus (Schedules / Drop-offs / Priority)",
        "Book a Trip",
        "View Recent Trips (by date)",
        "Search Passenger (by last name)",
        "Drop-off Counts (per trip)",
        "View Passenger Info (sorted by priority)",
        "Seating / Passenger Count (by date+trip)",
        "Load Passenger Information (manual)"
    };
    int choice = ui_menu("ARROWS EXPRESS — MAIN MENU", items, 8, 1);
    if (choice == 0) return 0;              /* Exit */
    if (choice < 0 || choice > 8) return -1;
    return choice;
}

/* In-memory entries for the chosen day */
typedef struct {
    PassengerInfo data;
    int count;
    int dd, mm, yyyy;
    int date_set;
} AppState;

static void handle_view_menus(void) {
    int sub;
    do {
        const char *items[] = {"Schedules", "Drop-off Points", "Priority Groups"};
        sub = ui_menu("ARROW EXPRESS MENUS", items, 3, 1);
        if (sub == 1) { ui_title("Schedules"); Schedules(); ui_pause(); }
        else if (sub == 2){ ui_title("Drop-off Points"); DropOffPoints(); ui_pause(); }
        else if (sub == 3){ ui_title("Priority Groups"); PriorityGroups(); ui_pause(); }
    } while (sub != 0);
}

static void save_record_line(FILE *fp, const AppState *S, int idx) {
    fprintf(fp, "Trip Number: AE%d\n", S->data.TripNum[idx]);
    if (S->data.EmbPoint[idx] == 1)
        fprintf(fp, "Embarkation Point: DLSU Manila Campus to South Gate Driveway\n");
    else
        fprintf(fp, "Embarkation Point: DLSU Laguna Campus to MRR Building - East Canopy\n");

    fprintf(fp, "Passenger Name: %s %s\n", S->data.First[idx], S->data.Last[idx]);
    fprintf(fp, "ID Number: %d\n", S->data.IDNum[idx]);

    switch (S->data.PrioGrp[idx]) {
        case 1: fprintf(fp, "Priority Group: Faculty and ASF with Inter-campus assignments\n"); break;
        case 2: fprintf(fp, "Priority Group: Students with Inter-campus enrolled subjects or enrolled in thesis using Inter-campus facilities\n"); break;
        case 3: fprintf(fp, "Priority Group: Researchers\n"); break;
        case 4: fprintf(fp, "Priority Group: School Administrators (Academic Coordinators level and up for Faculty and ASF, and Director level and up for APSP)\n"); break;
        case 5: fprintf(fp, "Priority Group: University Fellows\n"); break;
        case 6: fprintf(fp, "Priority Group: Employees and Students with official business\n"); break;
        default: break;
    }
    switch (S->data.DrpPoint[idx]) {
        case 1: fprintf(fp, "Drop-Off Point: Mamplasan Toll Exit\n"); break;
        case 2: fprintf(fp, "Drop-Off Point: Phase 5, San Jose Village\n"); break;
        case 3: fprintf(fp, "Drop-Off Point: Milagros Del Rosario Building - East Canopy\n"); break;
        case 4: fprintf(fp, "Drop-Off Point: Petron Gasoline Station along Gil Puyat Avenue\n"); break;
        case 5: fprintf(fp, "Drop-Off Point: Gate 4: Gokongwei Gate\n"); break;
        case 6: fprintf(fp, "Drop-Off Point: Gate 2: North Gate (HSSH)\n"); break;
        case 7: fprintf(fp, "Drop-Off Point: Gate 1: South Gate (LS Building Entrance)\n"); break;
        default: break;
    }
    fprintf(fp, "\n");
}

static void handle_book_trip(AppState *S) {
    char dayfile[64];
    if (!S->date_set) {
        GetCurrentDate(&S->dd, &S->mm, &S->yyyy);
        S->date_set = 1;
    }
    snprintf(dayfile, sizeof(dayfile), "data/TRIP-%d-%d-%d.txt", S->dd, S->mm, S->yyyy);

    ui_title("Book a Trip");
    int emb = GetEmbarkation();
    int trip = GetTripNo(emb);

    int taken = TripPassengerCounter(trip, S->dd, S->mm, S->yyyy);
    if (taken > 16) {
        ui_warn("Selected trip is full; moving you to the next trip.");
        trip = trip + 1;
        TripPassengerCounter(trip, S->dd, S->mm, S->yyyy);
    }

    int idx = S->count;
    S->data.EmbPoint[idx] = emb;
    S->data.TripNum[idx] = trip;

    ui_box("Passenger Details");
    printf("First name: ");
    scanf(" %29[^\n]", S->data.First[idx]);
    int c; while ((c = getchar()) != '\n' && c != EOF) {}
    printf("Last  name: ");
    scanf(" %29[^\n]", S->data.Last[idx]);
    while ((c = getchar()) != '\n' && c != EOF) {}

    S->data.IDNum[idx] = GetIDNumber();
    S->data.PrioGrp[idx] = GetPriority();
    S->data.DrpPoint[idx] = GetDropOffPoint(emb);

    FILE *fp = fopen(dayfile, "a");
    if (!fp) { perror("open dayfile"); return; }
    save_record_line(fp, S, idx);
    fclose(fp);

    S->count++;
    ui_ok("Booking saved.");
    ui_info(dayfile);
    ui_pause();
}

static void handle_view_recent(void) {
    ui_title("Recent Trips");
    ViewRecentTrips();
    ui_pause();
}

static void handle_search(const AppState *S) {
    ui_title("Search Passenger");
    SearchPassenger(S->count, S->data.TripNum, S->data.EmbPoint,
                    S->data.First, S->data.Last, S->data.IDNum,
                    S->data.PrioGrp, S->data.DrpPoint);
    ui_pause();
}

static void handle_drop_counts(const AppState *S) {
    ui_title("Drop-off Counts");
    DropOffPointCheck(S->count, S->data.TripNum, S->data.DrpPoint);
    ui_pause();
}

static void handle_view_passenger_info(const AppState *S) {
    ui_title("Passenger Info by Priority");
    ViewPassengerInfo(S->count, S->data.TripNum, S->data.EmbPoint,
                      S->data.First, S->data.Last, S->data.IDNum,
                      S->data.PrioGrp, S->data.DrpPoint);
    ui_pause();
}

static void handle_seating(void) {
    ui_title("Seating / Passenger Count");
    PassengerCountTripNum();
    ui_pause();
}

static void handle_load_manual(AppState *S) {
    ui_title("Load Passenger Information");
    printf("Date (dd-mm-yyyy): ");
    scanf("%d%*c%d%*c%d", &S->dd, &S->mm, &S->yyyy);
    int c; while ((c = getchar()) != '\n' && c != EOF) {}
    S->date_set = 1;

    int idx = S->count;
    S->data.EmbPoint[idx] = LOADembark();
    while (S->data.EmbPoint[idx] == 0) {
        ui_warn("Invalid Embarkation. Try again.");
        S->data.EmbPoint[idx] = LOADembark();
    }

    if (S->data.EmbPoint[idx] == 1) {
        do {
            printf("\nTrip Number: AE");
            scanf("%d", &S->data.TripNum[idx]);
            while ((c = getchar()) != '\n' && c != EOF) {}
        } while (S->data.TripNum[idx] < 101 || S->data.TripNum[idx] > 109);
    } else {
        do {
            printf("\nTrip Number: AE");
            scanf("%d", &S->data.TripNum[idx]);
            while ((c = getchar()) != '\n' && c != EOF) {}
        } while (S->data.TripNum[idx] < 150 || S->data.TripNum[idx] > 160);
    }

    int taken = TripPassengerCounter(S->data.TripNum[idx], S->dd, S->mm, S->yyyy);
    if (taken > 16) {
        ui_warn("Trip full. Moving to next trip.");
        S->data.TripNum[idx] += 1;
        TripPassengerCounter(S->data.TripNum[idx], S->dd, S->mm, S->yyyy);
    }

    ui_box("Passenger Details");
    printf("First name: ");  scanf(" %29[^\n]", S->data.First[idx]);  while ((c = getchar())!='\n'&&c!=EOF){}
    printf("Last  name: ");  scanf(" %29[^\n]", S->data.Last[idx]);   while ((c = getchar())!='\n'&&c!=EOF){}
    printf("ID Number: ");   scanf("%d", &S->data.IDNum[idx]);        while ((c = getchar())!='\n'&&c!=EOF){}

    S->data.PrioGrp[idx] = LOADprio();
    while (S->data.PrioGrp[idx] == 0) {
        ui_warn("Invalid Priority. Try again.");
        S->data.PrioGrp[idx] = LOADprio();
    }

    S->data.DrpPoint[idx] = LOADdrop(S->data.TripNum[idx]);
    while (S->data.DrpPoint[idx] == 0) {
        ui_warn("Invalid Drop-Off. Try again.");
        S->data.DrpPoint[idx] = LOADdrop(S->data.TripNum[idx]);
    }

    char dayfile[64];
    snprintf(dayfile, sizeof(dayfile), "data/TRIP-%d-%d-%d.txt", S->dd, S->mm, S->yyyy);
    FILE *fp = fopen(dayfile, "a");
    if (!fp) { perror("open dayfile"); return; }
    save_record_line(fp, S, idx);
    fclose(fp);

    S->count++;
    ui_ok("Saved.");
    ui_info(dayfile);
    ui_pause();
}

void app_run(void) {
    AppState S; memset(&S, 0, sizeof(S));
    int choice;
    do {
        choice = main_menu();
        switch (choice) {
            case 1: handle_view_menus(); break;
            case 2: handle_book_trip(&S); break;
            case 3: handle_view_recent(); break;
            case 4: handle_search(&S); break;
            case 5: handle_drop_counts(&S); break;
            case 6: handle_view_passenger_info(&S); break;
            case 7: handle_seating(); break;
            case 8: handle_load_manual(&S); break;
            case 0: ui_ok("Goodbye!"); break;
            default: ui_warn("Invalid choice."); break;
        }
    } while (choice != 0);
}
