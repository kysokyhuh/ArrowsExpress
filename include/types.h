#ifndef TYPES_H
#define TYPES_H

#define LINE "=================================================="
#define MAX_RECORDS 260
#define NAME_LEN    30

typedef enum {
    ROUTE_MNL_TO_LAG = 1,
    ROUTE_LAG_TO_MNL = 2
} Route;

typedef enum {
    PRIO_FAC_ASF = 1,
    PRIO_STUDENTS,
    PRIO_RESEARCH,
    PRIO_ADMIN,
    PRIO_FELLOWS,
    PRIO_EMP_STUD_OFFICIAL
} Priority;

typedef struct {
    int CurrDate[MAX_RECORDS][3]; // [i][0]=dd, [i][1]=mm, [i][2]=yyyy
    int TripNum[MAX_RECORDS];
    int EmbPoint[MAX_RECORDS];
    char First[MAX_RECORDS][NAME_LEN];
    char Last[MAX_RECORDS][NAME_LEN];
    int IDNum[MAX_RECORDS];
    int PrioGrp[MAX_RECORDS];
    int DrpPoint[MAX_RECORDS];
} PassengerInfo;

#endif
