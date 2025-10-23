// MS2412_fun.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <unistd.h>
#include <time.h>
#include "MS2412_fun.h"

Host hosts[MAX_HOSTS];

// ---------------- Probability Function ----------------
int prob(int P) {
    int k, j;
    const int N = 20000;
    k = rand() % N;
    j = N * P / 100;
    if (k < j) return 0;
    else return 1;
}

// ---------------- Initialization ----------------
void initHosts() {
    for (int i = 0; i < MAX_HOSTS; i++) {
        sprintf(hosts[i].name, "TestP%d", i + 1);
        memset(hosts[i].port.data, 0, sizeof(hosts[i].port.data));
    }
    printf("Initialized %d hosts successfully.\n", MAX_HOSTS);
}

// ---------------- Random Packet Generator ----------------
void generatePacket(Port *p, const char *sender, const char *receiver) {
    int bytecount = MIN_PACKET_SIZE + rand() % (MAX_PACKET_SIZE - MIN_PACKET_SIZE + 1);
    p->data[0][0] = bytecount;
    for (int i = 1; i <= bytecount; i++) {
        p->data[0][i] = rand() % 256;
    }
    printf("%s sent a packet to %s (%d bytes)\n", sender, receiver, bytecount);
}

// ---------------- Test Program (Strip) ----------------
void TestP1() {
    if (prob(PROBABILITY) == 0) {
        generatePacket(&hosts[0].port, hosts[0].name, hosts[1].name);
    }
    if (hosts[0].port.data[1][0] != 0) {
        printf("%s received data: [", hosts[0].name);
        for (int i = 1; i <= hosts[0].port.data[1][0]; i++)
            printf("%d ", hosts[0].port.data[1][i]);
        printf("]\n");
        hosts[0].port.data[1][0] = 0; // clear buffer
    }
}

void TestP2() {
    if (prob(PROBABILITY) == 0) {
        generatePacket(&hosts[1].port, hosts[1].name, hosts[2].name);
    }
    if (hosts[1].port.data[1][0] != 0) {
        printf("%s received data.\n", hosts[1].name);
        hosts[1].port.data[1][0] = 0;
    }
}

void TestP3() {
    if (prob(PROBABILITY) == 0) {
        generatePacket(&hosts[2].port, hosts[2].name, hosts[0].name);
    }
    if (hosts[2].port.data[1][0] != 0) {
        printf("%s received data.\n", hosts[2].name);
        hosts[2].port.data[1][0] = 0;
    }
}

// ---------------- LAN Connector ----------------
void Connector() {
    int activeInputs = 0;
    int inputIndex = -1;

    for (int i = 0; i < MAX_HOSTS; i++) {
        if (hosts[i].port.data[0][0] != 0) {
            activeInputs++;
            inputIndex = i;
        }
    }

    if (activeInputs == 0)
        return;

    if (activeInputs > 1) {
        printf("[LAN] Collision detected! All packets lost.\n");
        for (int i = 0; i < MAX_HOSTS; i++)
            hosts[i].port.data[0][0] = 0;
        return;
    }

    for (int i = 0; i < MAX_HOSTS; i++) {
        if (i != inputIndex && hosts[i].port.data[1][0] == 0) {
            int count = hosts[inputIndex].port.data[0][0];
            hosts[i].port.data[1][0] = count;
            for (int j = 1; j <= count; j++) {
                hosts[i].port.data[1][j] = hosts[inputIndex].port.data[0][j];
            }
        }
    }

    hosts[inputIndex].port.data[0][0] = 0; // clear after sending
}

// ---------------- Scheduler ----------------
void Scheduler() {
    char ch;
    int i;

    do {
        for (i = 0; i < 5; i++) {  // 5 iterations
            TestP1();
            TestP2();
            TestP3();
            Connector();
        }

        printf("\n 5 iterations complete. Press Enter to continue, q to quit...\n");
        ch = getchar();

        if (ch != '\n') {
            while(getchar() != '\n'); // extra characters clear
        }

    } while (ch != 'q');
}
