#ifndef ROSTER_H
#define ROSTER_H

#include <stddef.h>

/* One passenger record (roster CSV fields) */
typedef struct {
    char first[30];
    char last[30];
    int  id;
    int  prio;    /* 1..6  (lower is higher priority) */
    int  emb;     /* 1=Manila→Laguna, 2=Laguna→Manila */
    int  drop;    /* 1..3 (MNL→LAG) or 4..7 (LAG→MNL) */
} RPassenger;

/* Info about someone who got displaced */
typedef struct {
    RPassenger pax;
    int from_trip;
    int to_trip;
} Displaced;

void roster_path(char *out, size_t n, int trip, int dd, int mm, int yyyy);

/* Load/save roster file. Returns number of entries. */
int  roster_load(const char *path, RPassenger *arr, int max);
int  roster_save(const char *path, const RPassenger *arr, int n);

/* Core logic: add with priority, possibly displacing passengers down the chain.
   Returns the final trip the NEW passenger ended up on.
   If someone got displaced from the FIRST trip touched, *out_disp will be filled (optional).
*/
int  roster_add_with_priority(int trip, int dd, int mm, int yyyy,
                              const RPassenger *newp,
                              Displaced *out_disp);

/* Count passengers in a roster (convenience wrapper) */
int  roster_count(int trip, int dd, int mm, int yyyy);

#endif
