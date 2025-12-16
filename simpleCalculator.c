#include<stdio.h>
#include<math.h>
int main(){
    
    int choice;
    double a,b;
    while(1)
    {
        printf("\n\n----------------------------------");
        printf("\nWelcome to Simple calculator\n");
        printf("\nChoose one of the following options\n");
        printf("1. Add\n");
        printf("2. Subtract\n");
        printf("3. Multiply\n");
        printf("4. Divide\n");
        printf("5. Modulus\n");
        printf("6. power\n");
        printf("7. Exit\n");
        printf("Now enter your choice: ");
        scanf("%d",&choice);
        if(choice==7){
            break;
        }
        printf("Please enter the first number: ");
        scanf("%lf",&a);
        printf("Please enter the second number: ");
        scanf("%lf",&b);
        if(choice==1){
            printf("Result of the given operation is: %.2lf\n",a+b);
        }
        else if(choice==2){
            printf("Result of the given operation is: %.2lf\n",a-b);
        }
        else if(choice==3){
            printf("Result of the given operation is: %.2lf\n",a*b);
        }
        else if(choice==4){
            if(b!=0)printf("Result of the given operation is: %.2lf\n",a/b);
            else {
                printf("Invalid Argument for Division.\n");
            }
        }
        else if(choice==5){
            if(b==0){
                printf("Invalid Argument for Division.\n");
            }
            else printf("Result of the given operation is: %d\n",(int)a%(int)b);
        }
        else if(choice==6){
            printf("Result of the given operation is: %.2lf\n",pow(a,b));
        }
        else{
            printf("Enter valid number.\n");
        }
    }
    
    return 0;
}