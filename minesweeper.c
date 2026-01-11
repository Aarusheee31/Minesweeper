#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int rows, cols, bombs;

void setupLevel(int level) {
    if(level == 1) { rows = 5; cols = 5; bombs = 3; }
    else if(level == 2) { rows = 8; cols = 8; bombs = 10; }
    else { rows = 10; cols = 10; bombs = 20; }
}

void printBoard(char board[rows][cols]) {
    printf("\n   ");
    for(int i=0; i<cols; i++) printf("%2d ", i);
    printf("\n");

    for(int i=0; i<rows; i++) {
        printf("%2d ", i);
        for(int j=0; j<cols; j++) {
            printf(" %c ", board[i][j]);
        }
        printf("\n");
    }
}

void placeBombs(char board[rows][cols]) {
    int placed = 0;
    while(placed < bombs) {
        int r = rand() % rows;
        int c = rand() % cols;
        if(board[r][c] != 'B') {
            board[r][c] = 'B';
            placed++;
        }
    }
}

int countBombs(char board[rows][cols], int x, int y) {
    int count = 0;
    int dx[] = {-1,-1,-1,0,0,1,1,1};
    int dy[] = {-1,0,1,-1,1,-1,0,1};

    for(int k=0; k<8; k++) {
        int nx = x + dx[k];
        int ny = y + dy[k];
        if(nx>=0 && nx<rows && ny>=0 && ny<cols) {
            if(board[nx][ny] == 'B')
                count++;
        }
    }
    return count;
}

void fillNumbers(char board[rows][cols]) {
    for(int i=0;i<rows;i++) {
        for(int j=0;j<cols;j++) {
            if(board[i][j] != 'B') {
                int n = countBombs(board,i,j);
                board[i][j] = n + '0';
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int level;
    printf("Choose level:\n1. Easy\n2. Medium\n3. Hard\n> ");
    scanf("%d",&level);

    setupLevel(level);

    char board[rows][cols];
    char view[rows][cols];

    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            board[i][j] = '0';
            view[i][j] = '-';
        }
    }

    placeBombs(board);
    fillNumbers(board);

    int revealed = 0;
    int safeCells = rows*cols - bombs;

    while(1) {
        printBoard(view);

        int r,c;
        printf("\nEnter row and col: ");
        scanf("%d %d",&r,&c);

        if(r<0||c<0||r>=rows||c>=cols){
            printf("Invalid!\n");
            continue;
        }

        if(board[r][c] == 'B') {
            printf("\n💥 BOOM! You hit a bomb!\n");
            printBoard(board);
            break;
        }

        view[r][c] = board[r][c];
        revealed++;

        if(revealed == safeCells) {
            printf("\n🎉 YOU WON!!!!\n");
            printBoard(board);
            break;
        }
    }

    return 0;
}
