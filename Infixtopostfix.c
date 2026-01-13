#include<stdio.h>
#include<ctype.h>
#include<math.h>
#include<string.h>
int OpTop=-1,PostTop=-1;
char Postfixstack[100],Opstack[100],Infix[100];
int precedence(char c){
    switch (c)
    {
    case '^':
    case'$':return 3;
        /* code */
        break;
        case '*':case '/':return 2; break;
        case '-': case '+':return 1; break;
    
    default:
    return 0;
        break;
    }
}
void main(){
    int len;
    printf("Enter an infix Expression:");
    fgets(Infix,sizeof(Infix),stdin);
    // Infix[strcspn,"\n"]
    len=strlen(Infix);
    for(int i=0;i<=len;i++){
        if(Infix[i]=='('){
            Opstack[++OpTop]=Infix[i];
        }else if(isalnum(Infix[i])){
            Postfixstack[++PostTop]=Infix[i];
        }else if(Infix[1]==')'){
            while(Optop!=-1 && Opstack[OpTop]!='('){
                Postfixstack[++PostTop]==Opstack[--OpTop];

            }
            --OpTop;
        }else{
            while(precedence(Infix[i])>precedence(Opstack[OpTop])){
                Postfixstack[++PostTop]=Opstack[--OpTop];
            }
            --OpTop;
        }


    }
    while(OpTop!=-1){
        Postfixstack[++PostTop]=Opstack[--OpTop];
    }
    printf("\n");
    for(int i=0;i<len;i++){
        printf("%c",Postfixstack[i]);
    }
}