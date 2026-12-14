#include<stdio.h>
#define MAX 200000

int q[MAX],par[MAX],path[MAX];
int rear=0;

int tonum(int b[]){
    int n=0,i;
    for(i=0;i<9;i++) n = n*10 + b[i];
    return n;
}

void toboard(int n,int b[]){
    int i;
    for(i=8; i>=0; i--){
        b[i]=n%10;
        n /= 10;
    }
}

int seen(int n){
    int i;
    for(i=0;i<rear;i++)
        if(q[i]==n) return 1;
    return 0;
}

void show(int n){
    int b[9],i;
    toboard(n,b);
    for(i=0;i<9;i+=3)
        printf("%d %d %d\n",b[i],b[i+1],b[i+2]);
    printf("\n");
}

int main(){
    int b[9],i,m,z,p,cur,next,n;
    int goal=123456780;
    int mv[4]={-3,3,-1,1};
    int front=0;

    printf("Enter the board (0 for blank):\n");
    for(i=0;i<9;i++) scanf("%d",&b[i]);

    q[rear]=tonum(b);
    par[rear]=-1;
    rear++;

    while(front<rear){
        cur=q[front];
        if(cur==goal) break;
        toboard(cur,b);
        z=0;
        while(b[z]!=0) z++;

        for(m=0;m<4;m++){
            p=z+mv[m];
            if(p<0||p>8) continue;
            if(mv[m]==-1 && z%3==0) continue;
            if(mv[m]==1 && z%3==2) continue;

            b[z]=b[p]; b[p]=0;
            next=tonum(b);
            if(!seen(next)){
                q[rear]=next;
                par[rear]=front;
                rear++;
            }
            b[p]=b[z]; b[z]=0;
        }
        front++;
    }

    if(front==rear){
        printf("No solution\n");
        return 0;
    }

    n=0;
    for(i=front;i!=-1;i=par[i]) path[n++]=q[i];
    for(i=n-1;i>=0;i--) show(path[i]);

    return 0;
}
