#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "genThreads.h"

int genThreads(int *bursts, int *arrival){
	int min = 5, max = 15;
	srand(time(NULL));
	int randomT = (rand() % (max - min + 1)) + min;
	printf("Threads generados: %d\n", randomT);

	int burst[randomT], arrival[randomT];
	for(int i = 0; i < randomT; i++){
		burst[i] = (rand() % 10) + 1;  // burst entre 1 y 10
		arrival[i] = rand() % 101; //arrival en tre 0 y 100 
		printf("Thread %d -> Burst: %d, Arrival: %d\n", i, burst[i], arrival[i]);
    }
	printf("-----------------------------------------------------\n");
	return randomT;
}
