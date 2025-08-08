#ifndef IO_H
#define IO_H

/* file viewing */
void DisplayContent(const char *FILENAME);
void ViewRecentTrips(void);

/* input helpers used by app.c */
void GetCurrentDate(int *dd, int *mm, int *yyyy);
int  GetEmbarkation(void);         /* 1 = Manila→Laguna, 2 = Laguna→Manila */
int  GetTripNo(int embark);        /* validates AE range based on embark */
int  GetPriority(void);            /* 1..6 (menu) */
int  GetDropOffPoint(int embark);  /* returns 1..3 or 4..7 depending on route */
int  GetIDNumber(void);

#endif
