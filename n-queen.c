#include<stdio.h>
#define N 4


int board[N][N];

int safe(int r, int c)
{
    int i,j;

    for(i=0; i<r; i++)
        if(board[i][c])
            return 0;

    for(i = r-1, j = c-1; i>=0 && j>=0; i--, j--)
        if(board[i][j])
            return 0;


    for(i = r-1, j = c+1; i>=0 && j<N; i--, j++)
        if(board[i][j])
            return 0;

    return 1;
}

int solve(int r)
{
    int c;
    if(r == N)
        return 1;

    for(c=0; c<N; c++)
    {
        if(safe(r, c)) {
            board[r][c] = 1;

            if(solve(r+1))
                return 1;

            board[r][c] = 0;
        }
    }
    return 0;
}


int main()
{
    int i, j;

    if(solve(0))
    {
        for(i=0;i<N;i++) {
            for(j=0; j<N; j++)
                printf("%d ", board[i][j]);
            printf("\n");
        }
    }
    else
        printf("No solution\n");

    return 0;
}
