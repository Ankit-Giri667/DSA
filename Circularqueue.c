#include<stdio.h>
#define maxsize 10
struct CircularQueue{
    int item [maxsize];
    int front;
    int rear;
}; typedef struct CircularQueue que;

void Enqueue(que *q){
    if(q->front==(q->rear+1)%maxsize){
        printf("Queue is full");
    } else{
        int val;
        printf("Enter an value to be inserted:");
        scanf("%d",&val);
        q->rear=(q->rear+1)%maxsize;
        q->item[q->rear]=val;
    }
}

void Dequeue (que *q){
    if (q->rear==q->front){
        printf("Queue is empty ");
    } else{
        printf("Delete item:",q->item[q->front]);
        q->front=(q->front+1)%maxsize;
        printf("after delete: %d",q->item[q->front]);
    }   
}

void Display (que *q){
    if (q->rear==q->front)
    {
      printf("Queue is empty ");
    }else{
        printf("The elements in the queue are:");
        for (int i =(q->front+1)%maxsize; i!=q->rear; i=(i+1)%maxsize)
        {
           printf("%d",q->item[i]);
        }
        printf("%d",q->item[q->rear]);   
    }
}
int main(){
    que *q;
    q->rear=maxsize-1;
    q->front=maxsize-1;
    int choice;
    printf("Queue Menu");
    
    while (1)
    {
        printf("\n1.Enqueue \n2.Dequeue \n3.Display \n4.Exit");
        printf("\nEnter Your choice:");   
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