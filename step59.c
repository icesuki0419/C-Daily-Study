#include <stdio.h>
#define CAPACITY 100

int heap[CAPACITY];
int size = 0;

void insert(int value) {
    if (size >= CAPACITY) {
        return;
    }

    int index = size;
    heap[index] = value;
    size++;

    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index] < heap[parent]) {
            int temp = heap[index];
            heap[index] = heap[parent];
            heap[parent] = temp;

            index = parent;
        } else {
            break;
        }
    }
}

int removeMin(void) {
    if (size == 0) {
        return -1;
    }

    int minVal = heap[0];
    size--;

    if (size > 0) {
        heap[0] = heap[size];
        int index = 0;

        while (index * 2 + 1 < size) {
            int left = index * 2 + 1;
            int right = index * 2 + 2;
            int smallest = left;

            if (right < size && heap[right] < heap[smallest]) {
                smallest = right;
            }

            if (heap[index] <= heap[smallest]) {
                break;
            }

            int temp = heap[index];
            heap[index] = heap[smallest];
            heap[smallest] = temp;

            index = smallest;
        }
    }

    return minVal;
}

int main(void) {
    int m;
    scanf("%d", &m);

    for (int i = 0; i < m; i++) {
        int cmd;
        scanf("%d", &cmd);

        if (cmd == 1) {
            int x;
            scanf("%d", &x);
            insert(x);
        } else if (cmd == 2) {
            int res = removeMin();
            if (res == -1) {
                printf("EMPTY\n");
            } else {
                printf("%d\n", res);
            }
        }
    }

    return 0;
}