#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 6

typedef struct {
    int id, items;
    char name[30];
    float bill;
} Customer;

/* 1. Linear Queue (Regular Counter) */
Customer regQ[MAX];
int rFront = 0, rRear = -1, rCount = 0;

/* 2. Circular Queue (Express Counter: <= 5 items) */
Customer expQ[MAX];
int eFront = -1, eRear = -1, eCount = 0;

/* 3. Deque (VIP / Priority Counter) */
Customer vipDQ[MAX];
int dFront = -1, dRear = -1, dCount = 0;

int token = 101, served = 0;
float revenue = 0.0f;

Customer getCustomer() {
    Customer c;
    c.id = token++;
    printf("Name: ");       scanf(" %[^\n]", c.name);
    printf("Items: ");      scanf("%d", &c.items);
    printf("Bill (Rs.): "); scanf("%f", &c.bill);
    return c;
}

/* Linear Queue Operations */
void enqRegular(Customer c) {
    if (rRear == MAX - 1) { printf("[!] Regular Counter Full!\n"); return; }
    regQ[++rRear] = c;
    rCount++;
    printf("[+] Token #%d (%s) -> REGULAR Counter\n", c.id, c.name);
}

void deqRegular() {
    if (rFront > rRear) { printf("[!] Regular Counter Empty!\n"); return; }
    Customer c = regQ[rFront++];
    rCount--; served++; revenue += c.bill;
    printf("[BILL - REGULAR] #%d %s | Paid: Rs. %.2f\n", c.id, c.name, c.bill);
    if (rFront > rRear) { rFront = 0; rRear = -1; }
}

/* Circular Queue Operations */
void enqExpress(Customer c) {
    if (eCount == MAX) {
        printf("[!] Express Full -> Routing to Regular Counter...\n");
        enqRegular(c);
        return;
    }
    if (eCount == 0) eFront = eRear = 0;
    else eRear = (eRear + 1) % MAX;
    expQ[eRear] = c;
    eCount++;
    printf("[+] Token #%d (%s) -> EXPRESS Counter (Slot %d)\n", c.id, c.name, eRear);
}

void deqExpress() {
    if (eCount == 0) { printf("[!] Express Counter Empty!\n"); return; }
    Customer c = expQ[eFront];
    if (eFront == eRear) eFront = eRear = -1;
    else eFront = (eFront + 1) % MAX;
    eCount--; served++; revenue += c.bill;
    printf("[BILL - EXPRESS] #%d %s | Paid: Rs. %.2f\n", c.id, c.name, c.bill);
}

/* Deque Operations (Front = VIP, Rear = Standard Priority / Cancel) */
void insertFrontVIP(Customer c) {
    if (dCount == MAX) { printf("[!] Priority Deque Full!\n"); return; }
    if (dCount == 0) dFront = dRear = 0;
    else dFront = (dFront - 1 + MAX) % MAX;
    vipDQ[dFront] = c;
    dCount++;
    printf("[*] VIP Token #%d (%s) -> FRONT of Priority Counter\n", c.id, c.name);
}

void insertRearVIP(Customer c) {
    if (dCount == MAX) { printf("[!] Priority Deque Full!\n"); return; }
    if (dCount == 0) dFront = dRear = 0;
    else dRear = (dRear + 1) % MAX;
    vipDQ[dRear] = c;
    dCount++;
    printf("[+] Priority Token #%d (%s) -> REAR of Priority Counter\n", c.id, c.name);
}

void deleteFrontVIP() {
    if (dCount == 0) { printf("[!] Priority Counter Empty!\n"); return; }
    Customer c = vipDQ[dFront];
    if (dFront == dRear) dFront = dRear = -1;
    else dFront = (dFront + 1) % MAX;
    dCount--; served++; revenue += c.bill;
    printf("[BILL - PRIORITY] #%d %s | Paid: Rs. %.2f\n", c.id, c.name, c.bill);
}

void deleteRearVIP() {
    if (dCount == 0) { printf("[!] Priority Counter Empty!\n"); return; }
    Customer c = vipDQ[dRear];
    if (dFront == dRear) dFront = dRear = -1;
    else dRear = (dRear - 1 + MAX) % MAX;
    dCount--;
    printf("[-] Cancelled Token #%d (%s) from REAR\n", c.id, c.name);
}

void displayDashboard() {
    int i, idx;
    printf("\n--- LIVE COUNTERS (Served: %d | Revenue: Rs. %.2f) ---\n", served, revenue);
    printf("Regular  (Linear)  [%d]: ", rCount);
    for (i = rFront; i <= rRear; i++) printf("[#%d %s] ", regQ[i].id, regQ[i].name);

    printf("\nExpress (Circular) [%d]: ", eCount);
    for (i = 0, idx = eFront; i < eCount; i++, idx = (idx + 1) % MAX)
        printf("[#%d %s] ", expQ[idx].id, expQ[idx].name);

    printf("\nPriority  (Deque)  [%d]: ", dCount);
    for (i = 0, idx = dFront; i < dCount; i++, idx = (idx + 1) % MAX)
        printf("[#%d %s] ", vipDQ[idx].id, vipDQ[idx].name);
    printf("\n-------------------------------------------------------\n");
}

int main() {
    int ch;
    printf("=== MULTI-COUNTER BILLING SYSTEM (Shubham Kumar Patel | 25EACCS296) ===\n");
    while (1) {
        printf("\n1.Add Customer (Auto)  2.Add VIP (Front)  3.Add Priority (Rear)\n");
        printf("4.Bill Regular  5.Bill Express  6.Bill Priority  7.Cancel Rear  8.Status  0.Exit\nChoice: ");
        if (scanf("%d", &ch) != 1) { while (getchar() != '\n'); continue; }

        switch (ch) {
            case 1: { Customer c = getCustomer(); (c.items <= 5) ? enqExpress(c) : enqRegular(c); break; }
            case 2: insertFrontVIP(getCustomer()); break;
            case 3: insertRearVIP(getCustomer());  break;
            case 4: deqRegular();     break;
            case 5: deqExpress();     break;
            case 6: deleteFrontVIP(); break;
            case 7: deleteRearVIP();  break;
            case 8: displayDashboard(); break;
            case 0: printf("Final Revenue: Rs. %.2f\n", revenue); return 0;
            default: printf("Invalid choice!\n");
        }
    }
}