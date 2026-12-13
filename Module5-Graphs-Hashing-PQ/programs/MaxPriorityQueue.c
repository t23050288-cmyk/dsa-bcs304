#include <stdio.h>
#define MAX 20

int heap[MAX + 1], n = 0;                 /* max heap, index starts at 1 */

void insert(int x) {
    int i;
    if (n == MAX) { printf("FULL\n"); return; }
    i = ++n;
    while (i > 1 && heap[i / 2] < x) { heap[i] = heap[i / 2]; i /= 2; }   /* move parent down */
    heap[i] = x;
}

int deleteMax(void) {
    int item, last, i, child;
    if (n == 0) { printf("EMPTY\n"); return -1; }
    item = heap[1]; last = heap[n--];
    for (i = 1, child = 2; child <= n; i = child, child *= 2) {
        if (child < n && heap[child] < heap[child + 1]) child++;           /* larger child */
        if (last >= heap[child]) break;
        heap[i] = heap[child];
    }
    heap[i] = last;
    return item;
}

void display(void) { int i; for (i = 1; i <= n; i++) printf("%d ", heap[i]); printf("\n"); }

int main(void) {
    int a[] = {20, 12, 35, 15, 10, 40, 25}, i;
    for (i = 0; i < 7; i++) { insert(a[i]); printf("after insert %2d: ", a[i]); display(); }
    printf("deleteMax = %d\n", deleteMax()); display();
    printf("deleteMax = %d\n", deleteMax()); display();
    return 0;
}
