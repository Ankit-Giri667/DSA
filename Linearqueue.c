#include<stdio.h>

#define Maxqueuesize 10

struct LinearQueue
{
    int item[Maxqueuesize];
    int front;
    int rear;
};
typedef struct LinearQueue que;


void Enqueue(que *q){
    int val;
    if (q->rear==Maxqueuesize-1){
        printf("Queue is full");
    }else{
        printf("Enter an value of enqueue:");
        scanf("%d",&val);
        q->rear++;
        q->item[q->rear]=val;
    }
}

void Dequeue (que *q){

    if (q->rear<q->front){
        printf("Queue is empty");
    }else {
        printf("befre dequeue: %d", q->item[q->front]);
        q->front++;
        printf("after dequeue: %d", q->item[q->front]);
    }
}

void Display(que *q){
    if (q->rear<q->front)
    {
        printf("Queue is empty");
    }else{
        for(int i=q->front;i<=q->rear;i++){
            printf("Queue data is:%d",q->item[i]);
        }
    }
    
}

int main(){
    que *q;
    q->rear=-1;
    q->front=0;
    int choice;
    printf("Queue Menu");
    while (1)
    {
        printf("\n1.Enqueue \n2.Dequeue \n3.Display \n4.Exit\n Enter your choice:");
        scanf("%d",&choice);
        switch (choice)
        {
        case 1: Enqueue(q);
            break;
            case 2: Dequeue(q);
            break;
            case 3: Display(q);
            break;
            case 4: return 0;
            break;
        
        default:
        printf("Invalid choice");
            break;
        }
    }
}