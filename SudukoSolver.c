#include<stdio.h>

int puzzle[9][9]={
    {3,0,0,0,2,0,0,7,0},
    {9,0,0,5,0,0,0,1,4},
    {0,1,6,3,7,0,0,0,8},
    {2,0,0,8,0,0,0,0,1},
    {5,0,0,0,4,1,8,0,0},
    {0,8,9,0,0,0,0,5,0},
    {0,0,5,0,1,0,2,8,0},
    {0,4,0,0,0,6,0,9,3},
    {7,3,1,0,8,2,0,0,0},
};

void print_puzzle(int puz[9][9]);
int valid_puzzle(int puz[9][9],int row,int col,int val);
int solve_puzzle(int puz[9][9],int row,int col);

int main(){
    printf("Orignal Puzzle\n");
    print_puzzle(puzzle);
    if(solve_puzzle(puzzle,0,0)){
        printf("Solved Puzzle: \n");
        print_puzzle(puzzle);
    }
    else printf("\nPuzzle is unsolvable");
    return 0;
}

int solve_puzzle(int puz[9][9],int row,int col){
    if(col==9){
        if(row==8) return 1;
        col=0;
        row++;
    }
    if(puz[row][col]>0){
        return solve_puzzle(puz,row,col+1);
    }
    for(int i=1;i<=9;i++){
        if(valid_puzzle(puz,row,col,i)){
            puz[row][col]=i;
            if(solve_puzzle(puz,row,col+1)){
                return 1;
            }
            puz[row][col]=0;
        }
    }
    return 0;
}
void print_puzzle(int puz[9][9]){
    printf("+-------+-------+-------+\n");
    for(int i=0;i<9;i++){
        for(int j=0;j<9;j++){
            if(j%3==0){
                printf("| ");
            }
            if(puz[i][j]!=0) printf("%d ",puz[i][j]);
            else printf("_ ");
        }
        printf("|\n");
        if((i+1)%3==0){
            printf("+-------+-------+-------+\n");
        }
    }
    return;
}
int valid_puzzle(int puz[9][9],int row,int col,int val){
    for(int i=0;i<9;i++){//valid column
        if(puz[row][i]==val) return 0;
    }
    for(int i=0;i<9;i++){//valid row
        if(puz[i][col]==val) return 0;
    }
    int i=row-row%3,j=col-col%3;
    for(int a=i;a<i+3;a++){
        for(int b=j;b<j+3;b++){
            if(puz[a][b]==val) return 0;
        }
    }
    return 1;
}