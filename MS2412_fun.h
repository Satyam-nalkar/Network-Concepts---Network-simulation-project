// MS2412_fun.h
#ifndef FUN_H
#define FUN_H

#include "MS2412_param.h"

// ---------------------------
// Data Structures
// ---------------------------
typedef struct {
    int data[2][MAX_BUFFER];   // [0] out buffer, [1] in buffer
} Port;

typedef struct {
    Port port;
    char name[10];
} Host;

// ---------------------------
// Function Declarations
// ---------------------------

// Probability function
int prob(int P);

// Initialization
void initHosts();

// Strips (Test Programs)
void TestP1();
void TestP2();
void TestP3();

// LAN Connector
void Connector();

// Scheduler (main loop)
void Scheduler();

#endif
