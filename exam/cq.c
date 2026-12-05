#include <stdio.h>

typedef struct {
} element;

const int size = 5;
int front = 0;
int rear = 0;
element queue[size];

void caddq(element item) {
    rear = (rear + 1) % size;
    if (rear == front) {
        printf("queue is full");
    } else {
        queue[rear] = item;
    }
}

element cdeleteq() {
    if (rear == front) {
        printf("queue is full");
    } else {
        front = (front + 1) % size;
        return queue[front];
    }
}
