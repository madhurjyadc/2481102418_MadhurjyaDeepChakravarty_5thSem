#include<stdio.h>


char b[9] = {' ',' ',' ',' ',' ',' ',' ',' ',' '};

void display()
{
    int i;
    printf("\n");

    for(i=0; i<9; i+=3) {
        printf("%c|%c|%c\n", b[i], b[i+1], b[i+2]);
        if(i < 6)
            printf("-----\n");
    }
}


int win()
{
    int w[8][3] = { {0,1,2}, {3,4,5}, {6,7,8},
                    {0,3,6}, {1,4,7}, {2,5,8},
                    {0,4,8}, {2,4,6} };
    int i;

    for(i = 0; i < 8; i++)
    {
        if(b[w[i][0]] != ' ' && b[w[i][0]] == b[w[i][1]] && b[w[i][1]] == b[w[i][2]])
            return 1;
    }
    return 0;
}

int main()
{
    char p = 'X';
    int moves=0, pos;


    while(moves < 9)
    {
        display();

        printf("Player %c, enter position (1-9): ", p);
        scanf("%d",&pos);
        pos--;

        if(pos<0 || pos>=9 || b[pos]!=' ') {
            printf("Invalid position! Try again.\n");
            continue;
        }

        b[pos] = p;
        moves++;


        if(win()) {
            display();
            printf("Winner: %c\n", p);
            return 0;
        }

        if(p == 'X')
            p = 'O';
        else
            p = 'X';
    }

    display();
    printf("It's a Draw!\n");
    return 0;
}
