#include <stdio.h>

#define MAX 10  

struct queue {
    int items[20];
    int front;
    int rear;
};

void initQueue(struct queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isEmpty(struct queue *q) {
    if (q->front == -1)
        return 1;
    return 0;
}

int isFull(struct queue *q) {
    if ((q->rear + 1) % MAX == q->front)
        return 1;
    return 0;
}

void enqueue(struct queue *q, int val) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(q)) {
        q->front = 0;
        q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % MAX;
    }
    q->items[q->rear] = val;
}

int dequeue(struct queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int val = q->items[q->front];
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX;
    }
    return val;
}

int main() {
    int n, tq, time = 0;
    int bt[10], rt[10], wt[10], tat[10];

    struct queue q;
    initQueue(&q);

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter burst time for process %d: ", i + 1);
        scanf("%d", &bt[i]);
        rt[i] = bt[i];
        enqueue(&q, i);
    }

    printf("Enter the time quantum: ");
    scanf("%d", &tq);

    while (!isEmpty(&q)) {
        int index = dequeue(&q);
        if (rt[index] > tq) {
            time += tq;
            rt[index] -= tq;
            enqueue(&q, index);
        } else {
            time += rt[index];
            wt[index] = time - bt[index];
            rt[index] = 0;
        }
    }

    for (int i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
    }

    printf("\nProcess\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n", i + 1, bt[i], wt[i], tat[i]);
    }

    return 0;
}



