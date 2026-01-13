#include<stdio.h>
#define Maxqueuesize 10

struct PQueue
{
    int item[Maxqueuesize];
    int front;
    int rear;
};
typedef struct PQueue que;

void Enqueue(que *q){
if(q->rear==Maxqueuesize-1){
    printf("Queue is full");
}else{
    int value;
    printf("enter the value to be inserted:");
    scanf("%d",&value);
    q->rear++;
    q->item[q->rear]=value;

}
}
void Dequeue(que *q){
    if(q->rear<q->front){
        printf("queue is empty\n");
    }else{
        int minIndex=q->front;  
        for(int i=q->front+1;i<=q->rear;i++){
            if(q->item[i]<q->item[minIndex]){
                minIndex=i;
            }
        }
        for(int i=minIndex;i<=q->rear;i++){
            q->item[i]=q->item[i+1];
        }
        q->rear--;
    }
}
void Dequeue(que *q){
    if(q->rear<q->front){
        printf("queue is empty\n");
    }else{
        int maxIndex=q->front;  
        for(int i=q->front+1;i<=q->rear;i++){
            
        }
    }
}

void Display(que *q){
    if(q->rear<q->front){
        printf("queue is empty");
    }else{
        for(int i=q->front;i<=q->rear;i++){
            printf("queue data is %d",q->item[i]);
        }
    }
}
int main(){
    que *q;
    q->rear=-1;
    q->front=0;
    int choice;
    printf("Queue menu");

    while(1){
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