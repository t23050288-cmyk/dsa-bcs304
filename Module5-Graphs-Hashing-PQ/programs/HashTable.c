#include <stdio.h>
#define M 10

int table[M];

void init(void) { int i; for (i = 0; i < M; i++) table[i] = -1; }   /* -1 means empty */

void insertLP(int key) {                     /* linear probing */
    int i = key % M, count = 0;
    while (table[i] != -1 && count < M) { i = (i + 1) % M; count++; }
    if (count == M) { printf("table full\n"); return; }
    table[i] = key;
}

int searchLP(int key) {
    int i = key % M, count = 0;
    while (table[i] != -1 && count < M) {
        if (table[i] == key) return i;
        i = (i + 1) % M; count++;
    }
    return -1;
}

void display(void) {
    int i;
    for (i = 0; i < M; i++)
        if (table[i] == -1) printf("[%d] --\n", i); else printf("[%d] %d\n", i, table[i]);
}

int main(void) {
    int keys[] = {72, 27, 36, 24, 63, 81, 92, 101}, i;
    init();
    for (i = 0; i < 8; i++) insertLP(keys[i]);
    display();
    printf("search 92 -> slot %d\n", searchLP(92));
    printf("search 55 -> slot %d\n", searchLP(55));
    return 0;
}
