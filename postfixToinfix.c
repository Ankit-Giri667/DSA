#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#define max 100
char *stack[max];
int top=-1;
char *push(char *val){
    if(top==max-1){
        printf("Stack is full");
    }else{
        stack[++top]=val;
    }
}
char *pop(){
    if(top==-1){
        printf("stack is empty");

    }return stack[top--];
}
void convertpostfixTOinfix(char postfix[max]){
    char *op1,*op2;
    int len;
    len=strlen(postfix);
    for(int i=0;i<=len;i++){
        if(isalnum(postfix[i])){
            char *opsize= malloc(sizeof(postfix[i]));
            opsize[0]=postfix[i];
            opsize[1]='\0';
            push(opsize);
            
    }else if(postfix[i]=='+' || postfix[i]=='-' || postfix[i]=='*' || postfix[i]=='/' || postfix[i]=='^'){
       char *infix=(char *)malloc(strlen(op1)+strlen(op2));
        op1=pop();
        op2=pop();
        sprintf(infix,"(%s%c%s)",op1,postfix[i],op2);
        push(infix);
        free(op1);
        free(op2);

    }
}
char *result=pop();
printf("infix Expression is %s:",result);
}
int main(){
    char postfix[max];
    printf("Enter the postfix expression:");
    fgets(postfix,sizeof(postfix),stdin);
    convertpostfixTOinfix(postfix);
    return 0;
}