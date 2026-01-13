#include <stdio.h>
#include <string.h>

#define MAX 5

struct Book {
    int id;
    char name[50];
};

struct Book queue[MAX];
int front = -1, rear = -1;

void enqueue() {
    if (rear == MAX - 1) {
        printf("\nQueue is Full. Cannot add more books.\n");
        return;
    }
    if (front == -1)
        front = 0;

    rear++;
    printf("Enter Book ID: ");
    scanf("%d", &queue[rear].id);
    printf("Enter Book Name: ");
    scanf(" %[^\n]", queue[rear].name);
    printf("\nBook added successfully.\n");
}

void dequeue() {
    if (front == -1 || front > rear) {
        printf("\nQueue is Empty. No book to issue.\n");
        return;
    }

    printf(" Issued Book Details           \n");
    printf(" ID  :  %s \n", "Book Name");
    printf(" %d  %s \n", queue[front].id, queue[front].name);

    front++;
}

void display() {
    if (front == -1 || front > rear) {
        printf("\nNo books available.\n");
        return;
    }

    printf("      Books in Queue          \n");
    printf(" ID    Book Name              \n");

    for (int i = front; i <= rear; i++) {
        printf(" %d  %s \n", queue[i].id, queue[i].name);
    }

}

int main() {
    int choice;
    do {
        printf("   Book Management System\n");
        printf("1. Add Book\n");
        printf("2. Issue Book\n");
        printf("3. Display Books\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: enqueue(); break;
            case 2: dequeue(); break;
            case 3: display(); break;
            case 4: printf("\nExiting program.\n"); break;
            default: printf("\nInvalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}
