#include <stdio.h>
#include <string.h>

#define MAX 50

struct Issue {
    char sname[50];
    char sid[20];
    char faculty[30];
    char bname[50];
    char bid[20];
    char takenDate[20];
    char dueDate[20];
};

struct Issue q[MAX];
int front = -1, rear = -1;
void removeNewline(char *s) {
    s[strcspn(s, "\n")] = 0;
}

int isFull() {
    return (rear == MAX - 1);
}

int isEmpty() {
    return (front == -1 || front > rear);
}

void issueBook() {
    if (isFull()) {
        printf("\nQueue is FULL! Cannot issue more books.\n");
        return;
    }
    if (front == -1)
        front = 0;
    rear++;

    printf("\n--- ISSUE BOOK ---\n");

    printf("Student Name: ");
    fgets(q[rear].sname, sizeof(q[rear].sname), stdin);
    removeNewline(q[rear].sname);

    printf("Student ID: ");
    fgets(q[rear].sid, sizeof(q[rear].sid), stdin);
    removeNewline(q[rear].sid);

    printf("Faculty: ");
    fgets(q[rear].faculty, sizeof(q[rear].faculty), stdin);
    removeNewline(q[rear].faculty);

    printf("Book Name: ");
    fgets(q[rear].bname, sizeof(q[rear].bname), stdin);
    removeNewline(q[rear].bname);

    printf("Book ID: ");
    fgets(q[rear].bid, sizeof(q[rear].bid), stdin);
    removeNewline(q[rear].bid);

    printf("Book Taken Date (YYYY-MM-DD): ");
    fgets(q[rear].takenDate, sizeof(q[rear].takenDate), stdin);
    removeNewline(q[rear].takenDate);

    printf("Return Due Date (YYYY-MM-DD): ");
    fgets(q[rear].dueDate, sizeof(q[rear].dueDate), stdin);
    removeNewline(q[rear].dueDate);

    printf("\nBook Issued Successfully!\n");
}
void displayIssued() {
    if (isEmpty()) {
        printf("\nNo issued books right now.\n");
        return;
    }
    printf("\n--- ISSUED BOOK LIST ---\n");
    for (int i = front; i <= rear; i++) {
        printf("\nRecord %d\n", (i - front) + 1);
        printf("Student Name : %s\n", q[i].sname);
        printf("Student ID   : %s\n", q[i].sid);
        printf("Faculty      : %s\n", q[i].faculty);
        printf("Book Name    : %s\n", q[i].bname);
        printf("Book ID      : %s\n", q[i].bid);
        printf("Taken Date   : %s\n", q[i].takenDate);
        printf("Due Date     : %s\n", q[i].dueDate);
    }
}
void returnBook() {
    if (isEmpty()) {
        printf("\nNo issued books to return.\n");
        return;
    }

    char sid[20], bid[20], actualDate[20];

    printf("\n--- RETURN BOOK ---\n");

    printf("Enter Student ID: ");
    fgets(sid, sizeof(sid), stdin);
    removeNewline(sid);

    printf("Enter Book ID: ");
    fgets(bid, sizeof(bid), stdin);
    removeNewline(bid);

    int pos = -1;
    for (int i = front; i <= rear; i++) {
        if (strcmp(q[i].sid, sid) == 0 &&
            strcmp(q[i].bid, bid) == 0) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("\nRecord not found!\n");
        return;
    }

    printf("Actual Return Date (YYYY-MM-DD): ");
    fgets(actualDate, sizeof(actualDate), stdin);
    removeNewline(actualDate);

    printf("\nReturned Successfully!\n");
    printf("----- Return Slip -----\n");
    printf("Student Name : %s\n", q[pos].sname);
    printf("Student ID   : %s\n", q[pos].sid);
    printf("Faculty      : %s\n", q[pos].faculty);
    printf("Book Name    : %s\n", q[pos].bname);
    printf("Book ID      : %s\n", q[pos].bid);
    printf("Taken Date   : %s\n", q[pos].takenDate);
    printf("Due Date     : %s\n", q[pos].dueDate);
    printf("Returned On  : %s\n", actualDate);

    
    for (int i = pos; i < rear; i++) {
        q[i] = q[i + 1];
    }
    rear--;

    if (rear < front) {
        front = rear = -1;
    }
}


void countIssued() {
    if (isEmpty()) {
        printf("\nTotal issued books: 0\n");
    } else {
        printf("\nTotal issued books: %d\n", rear - front + 1);
    }
}

int main() {
    int ch;

    while (1) {
       
        printf("-------BOOK MANAGEMENT SYSTEM-------\n");
        printf("1. Issue Book\n");
        printf("2. Return Book\n");
        printf("3. Display Issued Books\n");
        printf("4. Count Issued Books\n");
        printf("0. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &ch);
        getchar();   

        if (ch == 1) issueBook();
        else if (ch == 2) returnBook();
        else if (ch == 3) displayIssued();
        else if (ch == 4) countIssued();
        else if (ch == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Wrong choice!\n");
        }
    }

    return 0;
}
