#ifndef SCHEDULING_H
#define SCHEDULING_H

void fifo(int randomT, int *burst, int *arrival);
void roundRobin(int randomT, int *burst, int *arrival);
void sjf(int randomT, int *burst, int *arrival);
void srtf(int randomT, int *burst, int *arrival);

#endif