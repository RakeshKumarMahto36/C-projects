#include<stdio.h>
#include<stdlib.h>
#include<time.h>
int main(){
    printf("Enter a world of guessing numbers.\n");
    int random,guess,no_of_guess;
    srand(time(NULL));
    random=(rand()%100)+1;
    printf("%d\n",random);

    do{
        printf("Guess a number between 1 to 100: ");
        scanf("%d",&guess);
        no_of_guess++;
        if (guess<random)
        {
            printf("Guess a larger number.\n");
        }
        else if(guess>random){
            printf("Guess a smaller number.\n");
        }
        else if(guess==random){
            printf("Congratulation you have guessed a correct number In %d tries.\n",no_of_guess);
        }
        else printf("enter a valid integer.\n");
        
    }
    while(guess!=random);
    printf("Bye!Bye!Thanks for playing.");
    return 0;
}