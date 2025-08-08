#ifndef TRIPS_H
#define TRIPS_H

/* existing ones you already had… */
int ActualPassengerCount(int TripNum, int dd, int mm, int yyyy);
int TripPassengerCounter (int TripNum, int dd, int mm, int yyyy);

void PassengerCountTripNum(void);
void SearchPassenger(int NUMofPASS, const int TripNum[], const int EmbPoint[],
                     const char First[][30], const char Last[][30],
                     const int IDnum[], const int Prio[], const int DropOff[]);
void ViewPassengerInfo(int NUMofPASS, const int TripNum[], const int EmbPoint[],
                       const char First[][30], const char Last[][30],
                       const int IDnum[], const int Prio[], const int DropOff[]);
void DropOffPointCheck(int NUMofPASS, const int TripNum[], const int DropOff[]);

/* NEW: a helper you can call instead of TripPassengerCounter, if you want a single API */
int AssignWithPriority(int startTrip, int dd, int mm, int yyyy,
                       const char *first, const char *last, int id,
                       int emb, int prio, int drop,
                       int *final_trip, /* out */
                       char *moved_name_first, char *moved_name_last, int *moved_from, int *moved_to);

#endif
