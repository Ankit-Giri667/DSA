#include<stdio.h>
int linearSearch(int arr[],int n,int target){
    for(int i=0;i<=n;i++){
        if(arr[i]==target){
            return i;
        }
        

    }
    return -1;
}
int main(){
    int arr[]={20,10,5,4,2};
    int n=5;
    // int result=linearSearch(arr,n,20);
    // if(result!=-1){
    //     printf("result:%d\n",result);
    // }
    // int result = linearSearch(arr,n,5);
    // if(result!=-1){
    //     printf("result:%d\n",result); //average case
    // }
    int result = linearSearch(arr,n,9);
    if(result!=-1){
        printf("result:%d\n",result); //worst case
    }
    return 0;

}