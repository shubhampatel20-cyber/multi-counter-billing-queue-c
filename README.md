# multi-counter-billing-queue-c
A menu-driven Multi-Counter Billing Queue System implemented in C using Linear Queue, Circular Queue, and Double-Ended Queue (Deque) for dynamic customer routing and load balancing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REGULAR 10
#define MAX_EXPRESS 6
#define MAX_DEQUE   8

/* Customer Record Structure */
typedef struct {
    int tokenId;
    char name[40];
    int itemCount;
    float billAmount;
    char category[20]; // "Regular", "Express", "VIP/Priority"
} Customer;

/* 1. Standard Linear Queue for Regular Counters */
typedef struct {
    Customer data[MAX_REGULAR];
    int front;
    int rear;
    int count;
} LinearQueue;

/* 2. Circular Queue for Express Counter (<= 5 items) */
typedef struct {
    Customer data[MAX_EXPRESS];
    int front;
    int rear;
    int count;
} CircularQueue;

/* 3. Double-Ended Queue (Deque) for VIP & Priority Service */
typedef struct {
    Customer data[MAX_DEQUE];
    int front;
    int rear;
    int count;
} Deque;

/* Global Counters & Stats */
LinearQueue regCounter1, regCounter2;
CircularQueue expressCounter;
Deque priorityCounter;

int nextToken = 101;
int totalServed = 0;
float totalRevenue = 0.0;

/* Initialization Functions */
void initLinearQueue(LinearQueue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

void initCircularQueue(CircularQueue *cq) {
    cq->front = -1;
    cq->rear = -1;
    cq->count = 0;
}

void initDeque(Deque *dq) {
    dq->front = -1;
    dq->rear = -1;
    dq->count = 0;
}

/* ---------------- LINEAR QUEUE OPERATIONS ---------------- */
int isLinearFull(LinearQueue *q) {
    return q->rear == MAX_REGULAR - 1;
}

int isLinearEmpty(LinearQueue *q) {
    return q->front > q->rear;
}

void enqueueLinear(LinearQueue *q, Customer c, int counterNo) {
    if (isLinearFull(q)) {
        printf("\n[!] Regular Counter %d is FULL. Please wait or try another counter.\n", counterNo);
        return;
    }
    q->rear++;
    q->data[q->rear] = c;
    q->count++;
    printf("\n[+] Token #%d (%s) assigned to REGULAR Counter %d (Position: %d)\n",
           c.tokenId, c.name, counterNo, q->count);
}

void dequeueLinear(LinearQueue *q, int counterNo) {
    if (isLinearEmpty(q)) {
        printf("\n[!] Regular Counter %d is currently IDLE (No customers).\n", counterNo);
        return;
    }
    Customer served = q->data[q->front];
    q->front++;
    q->count--;

    totalServed++;
    totalRevenue += served.billAmount;

    printf("\n[BILL GENERATED - REGULAR COUNTER %d]\n", counterNo);
    printf("Token: #%d | Customer: %s | Items: %d | Paid: Rs. %.2f\n",
           served.tokenId, served.name, served.itemCount, served.billAmount);

    /* Reset pointers when queue becomes completely empty */
    if (q->front > q->rear) {
        q->front = 0;
        q->rear = -1;
    }
}

/* ---------------- CIRCULAR QUEUE OPERATIONS ---------------- */
int isCircularFull(CircularQueue *cq) {
    return cq->count == MAX_EXPRESS;
}

int isCircularEmpty(CircularQueue *cq) {
    return cq->count == 0;
}

void enqueueCircular(CircularQueue *cq, Customer c) {
    if (isCircularFull(cq)) {
        printf("\n[!] Express Counter is FULL! Routing %s to Regular Counter...\n", c.name);
        if (regCounter1.count <= regCounter2.count)
            enqueueLinear(&regCounter1, c, 1);
        else
            enqueueLinear(&regCounter2, c, 2);
        return;
    }
    if (isCircularEmpty(cq)) {
        cq->front = 0;
        cq->rear = 0;
    } else {
        cq->rear = (cq->rear + 1) % MAX_EXPRESS;
    }
    cq->data[cq->rear] = c;
    cq->count++;
    printf("\n[+] Token #%d (%s) assigned to EXPRESS Counter (Circular Slot: %d)\n",
           c.tokenId, c.name, cq->rear);
}

void dequeueCircular(CircularQueue *cq) {
    if (isCircularEmpty(cq)) {
        printf("\n[!] Express Counter is IDLE (No customers).\n");
        return;
    }
    Customer served = cq->data[cq->front];
    if (cq->front == cq->rear) {
        cq->front = -1;
        cq->rear = -1;
    } else {
        cq->front = (cq->front + 1) % MAX_EXPRESS;
    }
    cq->count--;

    totalServed++;
    totalRevenue += served.billAmount;

    printf("\n[BILL GENERATED - EXPRESS COUNTER]\n");
    printf("Token: #%d | Customer: %s | Items: %d | Paid: Rs. %.2f\n",
           served.tokenId, served.name, served.itemCount, served.billAmount);
}

/* ---------------- DEQUE OPERATIONS ---------------- */
int isDequeFull(Deque *dq) {
    return dq->count == MAX_DEQUE;
}

int isDequeEmpty(Deque *dq) {
    return dq->count == 0;
}

/* Insert VIP / Senior Citizen at Front */
void insertFrontDeque(Deque *dq, Customer c) {
    if (isDequeFull(dq)) {
        printf("\n[!] Priority/VIP Deque Counter is FULL.\n");
        return;
    }
    if (isDequeEmpty(dq)) {
        dq->front = 0;
        dq->rear = 0;
    } else {
        dq->front = (dq->front - 1 + MAX_DEQUE) % MAX_DEQUE;
    }
    dq->data[dq->front] = c;
    dq->count++;
    printf("\n[★] VIP/Priority Token #%d (%s) placed at FRONT of Priority Counter!\n",
           c.tokenId, c.name);
}

/* Insert Standard Priority / Return Inquiry at Rear */
void insertRearDeque(Deque *dq, Customer c) {
    if (isDequeFull(dq)) {
        printf("\n[!] Priority/VIP Deque Counter is FULL.\n");
        return;
    }
    if (isDequeEmpty(dq)) {
        dq->front = 0;
        dq->rear = 0;
    } else {
        dq->rear = (dq->rear + 1) % MAX_DEQUE;
    }
    dq->data[dq->rear] = c;
    dq->count++;
    printf("\n[+] Priority Token #%d (%s) placed at REAR of Priority Counter.\n",
           c.tokenId, c.name);
}

/* Serve Customer from Front */
void deleteFrontDeque(Deque *dq) {
    if (isDequeEmpty(dq)) {
        printf("\n[!] Priority/VIP Counter is IDLE.\n");
        return;
    }
    Customer served = dq->data[dq->front];
    if (dq->front == dq->rear) {
        dq->front = -1;
        dq->rear = -1;
    } else {
        dq->front = (dq->front + 1) % MAX_DEQUE;
    }
    dq->count--;

    totalServed++;
    totalRevenue += served.billAmount;

    printf("\n[BILL GENERATED - PRIORITY/VIP COUNTER]\n");
    printf("Token: #%d | Customer: %s | Items: %d | Paid: Rs. %.2f\n",
           served.tokenId, served.name, served.itemCount, served.billAmount);
}

/* Cancel Last Joined Customer from Rear */
void deleteRearDeque(Deque *dq) {
    if (isDequeEmpty(dq)) {
        printf("\n[!] Priority/VIP Counter is EMPTY. Nothing to cancel.\n");
        return;
    }
    Customer removed = dq->data[dq->rear];
    if (dq->front == dq->rear) {
        dq->front = -1;
        dq->rear = -1;
    } else {
        dq->rear = (dq->rear - 1 + MAX_DEQUE) % MAX_DEQUE;
    }
    dq->count--;
    printf("\n[-] Token #%d (%s) left/cancelled from REAR of Priority Counter.\n",
           removed.tokenId, removed.name);
}

/* ---------------- DISPLAY STATUS ---------------- */
void displayAllCounters() {
    int i, idx;
    printf("\n====================================================================\n");
    printf("                 LIVE MULTI-COUNTER QUEUE DASHBOARD                 \n");
    printf("====================================================================\n");

    /* Regular Counter 1 */
    printf("1. REGULAR COUNTER 1 (Linear Queue) [%d/%d]: ", regCounter1.count, MAX_REGULAR);
    if (isLinearEmpty(&regCounter1)) {
        printf("Empty");
    } else {
        for (i = regCounter1.front; i <= regCounter1.rear; i++) {
            printf("[#%d %s (%d)] -> ", regCounter1.data[i].tokenId,
                   regCounter1.data[i].name, regCounter1.data[i].itemCount);
        }
        printf("END");
    }
    printf("\n");

    /* Regular Counter 2 */
    printf("2. REGULAR COUNTER 2 (Linear Queue) [%d/%d]: ", regCounter2.count, MAX_REGULAR);
    if (isLinearEmpty(&regCounter2)) {
        printf("Empty");
    } else {
        for (i = regCounter2.front; i <= regCounter2.rear; i++) {
            printf("[#%d %s (%d)] -> ", regCounter2.data[i].tokenId,
                   regCounter2.data[i].name, regCounter2.data[i].itemCount);
        }
        printf("END");
    }
    printf("\n");

    /* Express Counter */
    printf("3. EXPRESS COUNTER (Circular Queue, <=5 items) [%d/%d]: ", expressCounter.count, MAX_EXPRESS);
    if (isCircularEmpty(&expressCounter)) {
        printf("Empty");
    } else {
        idx = expressCounter.front;
        for (i = 0; i < expressCounter.count; i++) {
            printf("[#%d %s (%d)] -> ", expressCounter.data[idx].tokenId,
                   expressCounter.data[idx].name, expressCounter.data[idx].itemCount);
            idx = (idx + 1) % MAX_EXPRESS;
        }
        printf("END");
    }
    printf("\n");

    /* Priority/VIP Counter */
    printf("4. PRIORITY/VIP COUNTER (Deque) [%d/%d]: ", priorityCounter.count, MAX_DEQUE);
    if (isDequeEmpty(&priorityCounter)) {
        printf("Empty");
    } else {
        idx = priorityCounter.front;
        for (i = 0; i < priorityCounter.count; i++) {
            printf("[#%d %s (%s)] <-> ", priorityCounter.data[idx].tokenId,
                   priorityCounter.data[idx].name, priorityCounter.data[idx].category);
            idx = (idx + 1) % MAX_DEQUE;
        }
        printf("END");
    }
    printf("\n--------------------------------------------------------------------\n");
    printf("Total Customers Served: %d   |   Total Revenue: Rs. %.2f\n", totalServed, totalRevenue);
    printf("====================================================================\n");
}

/* ---------------- CUSTOMER ENTRY HELPER ---------------- */
Customer createCustomer(const char *category) {
    Customer c;
    c.tokenId = nextToken++;
    strcpy(c.category, category);

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", c.name);
    printf("Enter Number of Items: ");
    scanf("%d", &c.itemCount);
    printf("Enter Total Bill Amount (Rs.): ");
    scanf("%f", &c.billAmount);
    return c;
}

int main() {
    int choice;
    initLinearQueue(&regCounter1);
    initLinearQueue(&regCounter2);
    initCircularQueue(&expressCounter);
    initDeque(&priorityCounter);

    printf("============================================================\n");
    printf("   MULTI-COUNTER BILLING QUEUE SYSTEM (DSA PROJECT - C)     \n");
    printf("   Student: Shubham Kumar Patel | Roll No: 25EACCS296       \n");
    printf("============================================================\n");

    while (1) {
        printf("\n--- MAIN MENU ---\n");
        printf("1. Add Customer (Auto-Route: Express <=5 items / Regular >5 items)\n");
        printf("2. Add VIP / Senior Citizen Customer (Deque - Insert Front)\n");
        printf("3. Add Priority / Exchange Customer (Deque - Insert Rear)\n");
        printf("4. Process Bill at Regular Counter 1 (Linear Dequeue)\n");
        printf("5. Process Bill at Regular Counter 2 (Linear Dequeue)\n");
        printf("6. Process Bill at Express Counter (Circular Dequeue)\n");
        printf("7. Process Bill at Priority/VIP Counter (Deque - Delete Front)\n");
        printf("8. Cancel Last Customer at Priority Counter (Deque - Delete Rear)\n");
        printf("9. View All Counters & Revenue Dashboard\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // clear invalid input
            printf("Invalid input! Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1: {
                Customer c = createCustomer("Standard");
                if (c.itemCount <= 5) {
                    strcpy(c.category, "Express");
                    enqueueCircular(&expressCounter, c);
                } else {
                    strcpy(c.category, "Regular");
                    if (regCounter1.count <= regCounter2.count)
                        enqueueLinear(&regCounter1, c, 1);
                    else
                        enqueueLinear(&regCounter2, c, 2);
                }
                break;
            }
            case 2: {
                Customer c = createCustomer("VIP");
                insertFrontDeque(&priorityCounter, c);
                break;
            }
            case 3: {
                Customer c = createCustomer("Priority");
                insertRearDeque(&priorityCounter, c);
                break;
            }
            case 4:
                dequeueLinear(&regCounter1, 1);
                break;
            case 5:
                dequeueLinear(&regCounter2, 2);
                break;
            case 6:
                dequeueCircular(&expressCounter);
                break;
            case 7:
                deleteFrontDeque(&priorityCounter);
                break;
            case 8:
                deleteRearDeque(&priorityCounter);
                break;
            case 9:
                displayAllCounters();
                break;
            case 0:
                printf("\nExiting Multi-Counter Billing System. Final Revenue: Rs. %.2f\n", totalRevenue);
                exit(0);
            default:
                printf("\n[!] Invalid option. Please select between 0 and 9.\n");
        }
    }
    return 0;
}
