#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
void printbar(int id,int progress){
    int barlength=100;
    int BarsToShow=(float)progress/100*barlength;
    printf("\nTask %d: [",id);
    for(int i=0;i<barlength;i++){
        if(i<BarsToShow){
            printf("=");
        }else{
            printf(" ");
        }
    }
    if(progress<0){
        printf("] 0%%");
    }
    else if (progress>100) printf("] 100%%");
    else printf("] %d%%",progress);
}
void clear_screen(){
    #ifdef _Win32
        system("cls");
    #else
        system("clear");
    #endif
}
int main(){
    for(int progress=0;progress<=100;progress++){
        printbar(1,progress);
        printbar(2,4+progress);
        printbar(3,progress+15);
        sleep(1);
        clear_screen();
    }
    return 0;
}