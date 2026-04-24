#include <stdio.h>
#include "scheduling.h"

#define QUANTUM 2

//------------------------------FIFO--------------------------------

void fifo(int randomT, int *burst, int *arrival){
    int order[randomT], visited[randomT];
    for(int i = 0; i < randomT; i++) visited[i] = 0;

    for(int i = 0; i < randomT; i++){
        int minArr = -1;
        for(int j = 0; j < randomT; j++){
            if(!visited[j] && (minArr == -1 || arrival[j] < arrival[minArr]))
                minArr = j;
        }
        order[i] = minArr;
        visited[minArr] = 1;
    }

    int clock = 0;
    printf("\n--- FIFO Scheduling ---\n");
    for(int i = 0; i < randomT; i++){
        int idx = order[i];
        if(clock < arrival[idx]) clock = arrival[idx];
        printf("Thread %d -> Arrival: %d, Burst: %d\n", idx, arrival[idx], burst[idx]);
        clock += burst[idx];
    }
}

//------------------------------RR--------------------------------

void roundRobin(int randomT, int *burst, int *arrival){
    int remaining[randomT];
    for(int i = 0; i < randomT; i++) remaining[i] = burst[i];

    int clock = 0, done = 0;
    printf("\n--- Round Robin Scheduling (Quantum %d) ---\n", QUANTUM);

    while(done < randomT){
        int ran = 0;
        for(int i = 0; i < randomT; i++){
            if(remaining[i] > 0 && arrival[i] <= clock){
                ran = 1;
                int slice = remaining[i] > QUANTUM ? QUANTUM : remaining[i];
                printf("Thread %d -> Burst restante: %d, Empieza en: %d", i, remaining[i], clock);
                remaining[i] -= slice;
                clock += slice;
                if(remaining[i] == 0){
                    printf(", Termina en: %d\n", clock);
                    done++;
                } else {
                    printf(", Preempted en: %d\n", clock);
                }
            }
        }
        if(!ran) clock++;
    }
}

//------------------------------SJF--------------------------------

void sjf(int randomT, int *burst, int *arrival){
    int visited[randomT];
    for(int i = 0; i < randomT; i++) visited[i] = 0;

    int clock = 0, done = 0;
    printf("\n--- SJF Scheduling ---\n");

    while(done < randomT){
        int sel = -1;
        for(int i = 0; i < randomT; i++){
            if(!visited[i] && arrival[i] <= clock){
                if(sel == -1 || burst[i] < burst[sel])
                    sel = i;
            }
        }
        if(sel == -1){ clock++; continue; }

        printf("Thread %d -> Arrival: %d, Burst: %d\n", sel, arrival[sel], burst[sel]);
        clock += burst[sel];
        visited[sel] = 1;
        done++;
    }
}

//------------------------------STRF--------------------------------
void srtf(int randomT, int *burst, int *arrival){
    int remaining[randomT], done_flags[randomT];
    for(int i = 0; i < randomT; i++){
        remaining[i]  = burst[i];
        done_flags[i] = 0;
    }

    int clock = 0, done = 0;
    printf("\n--- SRTF Scheduling ---\n");

    while(done < randomT){
        int sel = -1;
        for(int i = 0; i < randomT; i++){
            if(!done_flags[i] && arrival[i] <= clock){
                if(sel == -1 || remaining[i] < remaining[sel])
                    sel = i;
            }
        }
        if(sel == -1){ clock++; continue; }

        remaining[sel]--;
        clock++;

        if(remaining[sel] == 0){
            done_flags[sel] = 1;
            printf("Thread %d -> Arrival: %d, Burst: %d, Termina en: %d\n",
                   sel, arrival[sel], burst[sel], clock);
            done++;
        }
    }
}