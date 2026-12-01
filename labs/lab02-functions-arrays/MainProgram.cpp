
#include "functions.hhp"
#include <stdexcept>
#include <iosteam>
// Implement each function. Keep unfinished stubs so the project still compiles.
int sumArray(const int arr[], int n) {
    int sum =0;
    for(int i=0;i<n;i++)
    {
    
        sum+=arr[i];
    }
}
return sum;
}
int findmax(const int arr[],int n ) {

    int max arr[0];
}
for(int i=1;i<n;i++ )
    if (arr[1]>=maxvalue){
        maxvalue=arr[1];
    }
}
return maxvalue;
}void reverseArray(int arr[], int n) 
int left=0;
int right=n-1;
while(left<right){
    int temp=arr[left];
    arr[left]=arr[right];
    arr[right]=temp;
    left++;
    right--;
}
}
bool isSorted(const int arr[], int n) {
    for(int i=1;i<n;i++){
        if (arr[i]<arr[i-1]){
            return false;
        
        }
    }
    return true;
}
int countGreaterThanAverage(const int arr[], int n) {
/*int main(){
    int sum=sumArray(arr,n)
    int count=0;
    for int(int i=0;i<n; i++){
        if (arr[i]n<sum)cout++;
    }
    return cout;
}    std::cout<<"start"<<std::endl;
    int arr[]={10,20,30,40,50;
    int n =5;
    std::cout<<sumAraay(arr,n)<<std::endl;
    std::cout<<findmax(arr,n)<<std::endl;
    std::cout<<"orginal Array"<<std::endl;
    for(int i=0 ; i<n; i++) {
        std::cout<<arr[i]<<"";
        
        
    }
