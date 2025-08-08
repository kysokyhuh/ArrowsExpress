#include <stdio.h>
#include <string.h>
#include "roster.h"

#define MAX_ROSTER 64
#define MAX_CAP    16

void roster_path(char *out, size_t n, int trip, int dd, int mm, int yyyy) {
    snprintf(out, n, "data/R-AE%d-%d-%d-%d.csv", trip, dd, mm, yyyy);
}

static void pax_copy(RPassenger *dst, const RPassenger *src) {
    *dst = *src;
}

int roster_load(const char *path, RPassenger *arr, int max) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    int n = 0;
    char line[256];
    while (n < max && fgets(line, sizeof(line), f)) {
        RPassenger p = {0};
        /* First,Last,ID,Prio,Emb,Drop */
        char first[64], last[64];
        int id, prio, emb, drop;
        if (sscanf(line, " %63[^,],%63[^,],%d,%d,%d,%d",
                   first, last, &id, &prio, &emb, &drop) == 6) {
            strncpy(p.first, first, sizeof(p.first)-1);
            strncpy(p.last,  last, sizeof(p.last)-1);
            p.id   = id;
            p.prio = prio;
            p.emb  = emb;
            p.drop = drop;
            arr[n++] = p;
        }
    }
    fclose(f);
    return n;
}

int roster_save(const char *path, const RPassenger *arr, int n) {
    FILE *f = fopen(path, "w");
    if (!f) return -1;
    for (int i = 0; i < n; i++) {
        fprintf(f, "%s,%s,%d,%d,%d,%d\n",
            arr[i].first, arr[i].last, arr[i].id,
            arr[i].prio,  arr[i].emb,  arr[i].drop);
    }
    fclose(f);
    return 0;
}

static int find_worst_priority_index(const RPassenger *arr, int n) {
    if (n <= 0) return -1;
    int worst_prio = arr[0].prio;
    int worst_idx  = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i].prio > worst_prio) {
            worst_prio = arr[i].prio;
            worst_idx  = i;
        }
    }
    /* FIFO among equals: worst_idx already earliest for that prio */
    return worst_idx;
}

static void erase_at(RPassenger *arr, int *n, int idx) {
    for (int i = idx; i < *n - 1; i++) arr[i] = arr[i+1];
    (*n)--;
}

static void insert_at(RPassenger *arr, int *n, int idx, const RPassenger *p) {
    if (*n >= MAX_ROSTER) return;
    if (idx < 0 || idx > *n) idx = *n;
    for (int i = *n; i > idx; i--) arr[i] = arr[i-1];
    arr[idx] = *p;
    (*n)++;
}

/* recursive place; returns final trip for 'p' */
static int place_with_priority_recursive(int trip, int dd, int mm, int yyyy,
                                         const RPassenger *p,
                                         Displaced *first_displaced) {
    char path[128];
    roster_path(path, sizeof(path), trip, dd, mm, yyyy);

    RPassenger roster[MAX_ROSTER];
    int n = roster_load(path, roster, MAX_ROSTER);

    if (n < MAX_CAP) {
        /* room: append */
        roster[n++] = *p;
        roster_save(path, roster, n);
        return trip;
    }

    /* full: compare priorities */
    int worst_idx = find_worst_priority_index(roster, n);
    int worst_pr  = roster[worst_idx].prio;

    if (p->prio < worst_pr) {
        /* evict earliest of worst priority, put new in its place */
        RPassenger evicted = roster[worst_idx];
        erase_at(roster, &n, worst_idx);
        insert_at(roster, &n, worst_idx, p);
        roster_save(path, roster, n);

        /* record the first displacement (for UI) */
        if (first_displaced && first_displaced->from_trip == 0) {
            first_displaced->pax = evicted;
            first_displaced->from_trip = trip;
            first_displaced->to_trip   = trip + 1;
        }
        /* push evicted to next trip recursively */
        return place_with_priority_recursive(trip + 1, dd, mm, yyyy, &evicted, first_displaced);
    } else {
        /* new pax is not higher priority: move them to next trip as-is */
        return place_with_priority_recursive(trip + 1, dd, mm, yyyy, p, first_displaced);
    }
}

int roster_add_with_priority(int trip, int dd, int mm, int yyyy,
                             const RPassenger *newp,
                             Displaced *out_disp) {
    Displaced tmp = {0};
    int final_trip = place_with_priority_recursive(trip, dd, mm, yyyy, newp, &tmp);
    if (out_disp) *out_disp = tmp;
    return final_trip;
}

int roster_count(int trip, int dd, int mm, int yyyy) {
    char path[128]; roster_path(path, sizeof(path), trip, dd, mm, yyyy);
    RPassenger roster[MAX_ROSTER];
    return roster_load(path, roster, MAX_ROSTER);
}
