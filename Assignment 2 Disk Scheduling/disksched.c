#include <stdio.h>
#include <stdlib.h>

void sort(int arr[], int n) {
    for(int i = 0; i < n-1; i++)
        for(int j = 0; j < n-i-1; j++)
            if(arr[j] > arr[j+1])
                arr[j] = arr[j] ^ arr[j+1] ^ (arr[j+1] = arr[j]);
}

int findIndex(int arr[], int n, int head){
    int i = 0;
    while(i < n && arr[i] < head) i++;
    return i;
}

int CSCAN(int arr[], int n, int head, int diskSize){
    sort(arr,n);
    int total = 0;
    int idx = findIndex(arr,n,head);

    for(int i = idx; i < n; i++){
        total += abs(arr[i] - head);
        head = arr[i];
    }
    
    total += abs((diskSize - 1) - head);
    head = 0;
    
    for(int i = 0; i < idx; i++){
        total += abs(arr[i] - head);
        head = arr[i];
    }

    return total;
}

int LOOK(int arr[], int n, int head){
    sort(arr,n);
    int total = 0;
    int idx = findIndex(arr,n,head);

    for(int i = idx; i < n; i++){
        total += abs(arr[i] - head);
        head = arr[i];
    }

    for(int i = idx-1; i >= 0; i--){
        total += abs(arr[i] - head);
        head = arr[i];
    }

    return total;
}

int CLOOK(int arr[], int n, int head){
    sort(arr,n);
    int total = 0;
    int idx = findIndex(arr,n,head);

    for(int i = idx; i < n; i++){
        total += abs(arr[i] - head);
        head = arr[i];
    }

    for(int i = 0; i < idx; i++){
        total += abs(arr[i] - head);
        head = arr[i];
    }

    return total;
}

int main(){
    int n, head, diskSize;
    printf("Enter number of requests: ");
    scanf("%d",&n);

    int req[n];
    printf("Enter requests:\n");
    for(int i=0;i<n;i++)
        scanf("%d",&req[i]);

    printf("Enter head position: ");
    scanf("%d",&head);

    printf("Enter disk size: ");
    scanf("%d",&diskSize);

    printf("\nSeek distance:\n");
    printf("C-SCAN: %d\n", CSCAN(req,n,head,diskSize));
    printf("LOOK  : %d\n", LOOK(req,n,head));
    printf("C-LOOK: %d\n", CLOOK(req,n,head));
}
