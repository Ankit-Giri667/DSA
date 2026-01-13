#include <stdio.h>
#define MaxSize 10

int stack[MaxSize], Top=-1;
void push(){
    int val;
    if(Top==MaxSize-1){
        printf("Stack ovrflow.");
    } else{
        printf("Enter the value to be inserted");
        scanf("%d",&val);
        Top++;
        stack [Top]=val;
    }
}
int isempty(){
    if(Top==-1){
        return 1;
    }else{
        return 0;
    }
}
int isfull(){
    if(Top==MaxSize-1){
        return 1;
    }else{
        return 0;
    }
}

void pop(){
if(isempty){
    printf("Stack is empty");
}else{
    Top--;
    printf("Stack: %d", stack[Top]);
}
}

void display(){
    for(int i=Top; i>=0; ){
        printf("%d",stack[i]);
    }
}

int main(){
    int choice;
    while(1){
        printf("Stack Menu");
        printf("\n1. push\n2.pop \n3. Display \n4. Exit");
        scanf("%d",&choice);

        switch (choice)
        {
        case 1: push();   
            break;
        case 2: pop();   
            break;
        case 3: display();   
            break;
        case 4: return 0;
            break;
        
        default:
        printf("Invalid choice");
            break;
        }
    }
}