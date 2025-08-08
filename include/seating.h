#ifndef SEATING_H
#define SEATING_H

/* Draw seating for normal capacity (13 seats). 
   Any seats beyond 13 are shown as blocked X. */
void NormalSeating(int NumPass);

/* Draw seating for special/worst-case capacity (17 seats). */
void WorstCaseSeating(int NumPass);

#endif
