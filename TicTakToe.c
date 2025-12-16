#include<stdio.h>
#include<stdlib.h> //sys funtion for clear screen
#include<time.h>

typedef struct {
    int player;
    int computer;
    int draw;
} Score;

int difficulty;
Score score= {0,0,0}; 

void input_difficulty();
void clear_screen();
void print_board(char board[3][3]);
int check_win(char board[3][3],char player);
int check_draw(char board[3][3]);
void play_game();
void human_move(char board[3][3]);
void computer_move(char board[3][3]);
int not_valid_move(char board[3][3],int row, int column);

int main(){
    srand(time(NULL)); 
    input_difficulty();
    int choice;
    do{
        play_game();
        printf("\nDo you want to play again? (1 for yes, 0 for no):");
        scanf("%d",&choice);
    }while(choice == 1);
    printf("Bye Bye!! Thanks for playing.");
    return 0;
}

void human_move(char board[3][3]){
    int count=0,i,j;
    for(i=0;i<3;i++){
        for(j=0;j<3;j++){
            if(board[i][j]==' ')
                count++;
        }
    }
    if(count == 1){
        board[i][j]='X';
        return;
    }
    int row, column;
    do{
        printf("Player X's turn.\nEnter row and column (1-3) for X: ");
        scanf("%d %d", &row, &column);
    }while(not_valid_move(board, row, column));
    board[row-1][column-1] = 'X';
}
void computer_move(char board[3][3]){
    for (int i=0; i<3; i++){
        for (int j=0; j<3; j++){
            if (board[i][j] == ' '){ // 1. Immediate win
                board[i][j] = 'O';
                if (check_win(board,'O')) {
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }
    for (int i=0; i<3; i++){
        for (int j=0; j<3; j++){
            if (board[i][j] == ' '){ // 2. Immediate block
                board[i][j] = 'X';
                if (check_win(board,'X')){
                    board[i][j] = 'O';
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }
    //God mode
    if (difficulty == 2){
        //3. play center if possible
        if (board[1][1] == ' '){
            board[1][1] = 'O';
            return;
        }
        //4. play corner if possible
        int corner[4][2] = {
            {0,0},{0,2},{2,0},{2,2}
        };
        for (int i = 0; i<4; i++){
            if (board[corner[i][0]][corner[i][1]] == ' '){
                board[corner[i][0]][corner[i][1]] = 'O';
                return;
            }
        }
    }
    for (int i=0; i<3; i++){
        for (int j=0; j<3; j++){
            if (board[i][j] == ' '){ // 5. First available move
                board[i][j] = 'O';
                return;
            }
        }
    }
}
int not_valid_move(char board[3][3],int row, int column){
    return row<1 || row>3 || column<1 || column>3 || board[row-1][column-1] != ' ';
}
void play_game(){     
    char board[3][3] = {
        {' ',' ',' '},
        {' ',' ',' '},
        {' ',' ',' '},
    };
    char current_player = rand() % 2 == 0 ? 'X' : 'O' ;
    print_board(board);
    while(1){
        if (current_player == 'X'){
            human_move(board);
            print_board(board);
            if (check_win(board, 'X')){
                score.player++;
                print_board(board);
                printf("Congratulations you have won.!!");
                break;
            }
            current_player = 'O';
        }else{
            computer_move(board);
            print_board(board);
            if (check_win(board, 'O')){
                score.computer++;
                print_board(board);
                printf("I won. But you played well...");
                break;
            }
            current_player = 'X';
        }
        if(check_draw(board)){
            score.draw++;
            print_board(board);
            printf("\nIt's a draw!");
            break;
        }       
    }
}
int check_draw(char board[3][3]){
    for(int i=0; i<3; i++){
        for (int j=0; j<3; j++){
            if (board[i][j]==' ') return 0;
        }
    }
    return 1;
}
int check_win(char board[3][3],char player){
    for (int i = 0; i < 3; i++){
        if (board[i][0]==player && board[i][1]==player && board[i][2]==player){
            return 1;
        }
        if (board[0][i]==player && board[1][i]==player && board[2][i]==player){
            return 1;
        }
    }
    if(board[0][0]==player && board[1][1]==player && board[2][2]==player) return 1;
    if(board[0][2]==player && board[1][1]==player && board[2][0]==player) return 1;
    return 0;
}
void print_board(char board[3][3]){
    clear_screen();
    printf("Score - Player X: %d, Computer: %d, Draw: %d\nTic Tac Toe\n\n",score.player,score.computer,score.draw);
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            printf(" %c",board[i][j]);
            if(j!=2) printf(" |");
        }
        printf("\n");
        if(i!=2) printf("---+---+---");
        printf("\n");
    }
    //printf("\nPlayer X's turn.\nEnter row and column (1-3) for X: ");
}
void clear_screen(){
    #ifdef _Win32
        system("cls");
    #else
        system("clear");
    #endif
}
void input_difficulty(){
    while(1){
        printf("Select difficulty Level:\n1 -- Human level (Standard)\n2 -- God (Impossible to Win)\nChoice: ");
        scanf("%d",&difficulty);
        if(difficulty!=1 && difficulty!=2){
            printf("Enter a valid choice!!\n");
        }
        else break;
    }
}