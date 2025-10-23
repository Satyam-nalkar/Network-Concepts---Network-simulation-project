// MS2412_main.c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "MS2412_fun.h"

int main() {
    srand(time(NULL));

    printf("\n==== Network Simulator (Network Concepts - Project) ====\n");
    initHosts();
    printf("Starting scheduler...\n\n");

    Scheduler(); // start the simulation

    return 0;
}
