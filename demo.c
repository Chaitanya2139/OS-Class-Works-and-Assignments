#include<stdio.h>
int main(){
    int a,b, c;
    printf("Enter first number\n ");
    scanf("%d", &a);
    printf("Enter second number\n ");
    scanf("%d", &b);
    c = a + b;
    printf("The sum of %d and %d is %d", a, b, c);
    return 0;
}
