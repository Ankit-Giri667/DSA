#include<stdio.h>
#include<stdlib.h>

struct node{
    int info;
    struct node *next;
};
typedef struct node *nodeType;
nodeType first=NULL;
nodeType Last=NULL;

void Insert_at_first(){
    nodeType newnode;
    int el;
    newnode=(newnode) malloc(sizeof(nodeType));
    printf("enter the data to be inserted at first:");
    scanf("%d",&el);
    newnode->info=el;
    if(first==NULL){
        newnode->next=NULL;
        first=newnode;
        last=newnode;
    }else{
        newnode->next=first;
        first=newnode;
    }
}
void Insert_at_last(){
    nodeType *newNode;
    int el;
    newNode=(nodeType*)malloc(sizeof(nodeType));
    printf("Enter the data to be insert at any position\n");
    scanf("")

}
void Insert_at_Anyposition(){
    nodeType *newNode;
    int el,pos,i;
    newNode=(nodeType*)malloc(sizeof(nodeType));    
    printf("Enter the data to be insert at any position\n");
    scanf("%d",&el);    
    printf("Enter the position to insert the new node\n");
    scanf("%d",&pos);   
    newNode->info=el;
    if(pos==1){
        newNode->next=first;
        first=newNode;
    }else{
        nodeType temp;
        temp=first;
        for(i=1;i<pos-1 && temp!=NULL;i++){
            temp=temp->next;
        }
        if(temp!=NULL){
            newNode->next=temp->next;
            temp->next=newNode;

}
        else{
            printf("The previous node is null\n");
        }
    }
}
void display(){
    nodeType temp;
    temp=first;
    if(first==NULL){
        printf("List is empty\n");
    }else{
        printf("The elements in the list are:\n");
        while(temp!=NULL){
            printf("%d\n",temp->info);
            temp=temp->next;
        }
    }
}

int main(){
    int choice;
    while(1){
        printf("1.Insert at first\n");
        printf("2.Insert at last\n");
        printf("3.Insert at any position\n");
        printf("4.Display\n");
        printf("5.Exit\n");
        printf("Enter your choice:\n");
        scanf("%d",&choice);
        switch(choice){
            case 1: Insert_at_first();
                    break;
            case 2: Insert_at_last();
                    break;
            case 3: Insert_at_Anyposition();
                    break;
            case 4: display();
                    break;
            case 5: exit(0);
            default: printf("Invalid choice\n");
        }
    }
    return 0;
}%d",&el);   /*-
    newNode->info=el;
    newNode->next=NULL;
    if(first==NULL){
        first=newNode;
        last=newNode;
    }else{
        last->next=newNode;
        last=newNode;
    }
}
    /*  1. free alocated memory
    2. Handle invalid inputs
    3. add delete function 
    4. add search function
    5. add count function
    */
