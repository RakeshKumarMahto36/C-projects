#include<stdio.h> 
#include<string.h> //strcspn()	Returns the length of a string up to the first occurrence of one of the specified characters

void create_account();
void deposit_money();
void withdraw_money();
void check_balance();

typedef struct {
    char name[50];
    int acc_no;
    float balance;
} Account;
int main()
{
    int choice;
    do
    {
        printf("\n***Bank Management System***\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Balance\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                create_account();
                break;
            case 2:
                deposit_money();
                break;
            case 3:
                withdraw_money();
                break;
            case 4:
                check_balance();
                break;
            case 5:
                printf("Closing the Bank. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while(choice != 5);

    return 0;
}
void create_account(){
    Account acc;
    FILE *fptr=  fopen("account.dat","ab+");
    if (fptr==NULL){
        printf("\nUnable To open file");
        return;
    }
    printf("\nEnter Your name: ");
    char c;
    do{
        c = getchar();
    }while (c !='\n' && c !=EOF); 
    fgets(acc.name,sizeof(acc.name),stdin);
    int index= strcspn(acc.name,"\n");
    acc.name[index]='\0';
    printf("Enter your account number: ");
    scanf("%d",&acc.acc_no);
    acc.balance=0;
    fwrite(&acc, sizeof(acc), 1, fptr); //(address of object that we have to write,size of object, how many objects you are writing, file pointer )
    fclose(fptr);
    printf("Account created successfully!!\n");
}
void deposit_money(){
    FILE *fptr=fopen("account.dat","rb+");
    if (fptr==NULL){
        printf("\nUnable To open file");
        return;
    }
    int acc_no;
    float money;
    Account acc_to_read;
    printf("Enter Account Number: ");
    scanf("%d",&acc_no);
    printf("Enter amount to deposite: ");
    scanf("%f",&money);
    while(fread(&acc_to_read,sizeof(acc_to_read),1,fptr)){
        if(acc_to_read.acc_no == acc_no){
            acc_to_read.balance += money;
            fseek(fptr, -sizeof(acc_to_read), SEEK_CUR);
            fwrite(&acc_to_read,sizeof(acc_to_read), 1,fptr);
            fclose(fptr);
            printf("Successfully Deposited Rs. %.2f. New balance is Rs. %.2f.\n",money,acc_to_read.balance);
            return; 
        }
    }
    fclose(fptr);
    printf("Account no. %d not Found in Records!!\nMoney could not be deposited.\n",acc_no);
}
void withdraw_money(){
    FILE *fptr=fopen("account.dat","rb+");
    if (fptr==NULL){
        printf("\nUnable To open file");
        return;
    }
    int acc_no;
    float money;
    Account acc_to_read;
    printf("Enter Account Number: ");
    scanf("%d",&acc_no);
    printf("Enter amount to withdraw: ");
    scanf("%f",&money);
    while(fread(&acc_to_read,sizeof(acc_to_read),1,fptr) !=EOF){
        if(acc_to_read.acc_no == acc_no){
            if(money<=acc_to_read.balance){
                acc_to_read.balance -= money;
                fseek(fptr, -sizeof(acc_to_read), SEEK_CUR);
                fwrite(&acc_to_read,sizeof(acc_to_read), 1,fptr);
                printf("Successfully Withdrawn Rs. %.2f. New balance is Rs. %.2f.\n",money,acc_to_read.balance);
            } 
            else{
                printf("Insufficient ammount.\n");           
            }
            fclose(fptr);
            return;
        }     
    }
    fclose(fptr);
    printf("Account no. %d not Found in Records!!\nMoney could not be deposited.\n",acc_no);
}
void check_balance(){
    FILE *fptr=fopen("account.dat","rb");
    if (fptr==NULL){
        printf("\nUnable To open file");
        return;
    }
    int acc_no;
    Account acc_read;
    printf("Enter your account number: ");
    scanf("%d",&acc_no);
    while(fread(&acc_read,sizeof(acc_read),1,fptr)){
        if(acc_read.acc_no==acc_no){
            printf("Your current balance is Rs. %.2f\n",acc_read.balance);
            fclose(fptr);
            return;
        }
    }
    fclose(fptr);
    printf("Account no. %d was not found!!\n",acc_no);
}