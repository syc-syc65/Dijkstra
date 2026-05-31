#include<stdio.h>

#define INF 1e9 //无穷大
#define mapsize 6

void Dijkstra(int map[mapsize][mapsize],int dist[],int start,int pre[])
{
    //前驱初始化
    for(int i=0;i<mapsize;i++) pre[i]=-1;
    //结点是否遍历完毕，初始化
    int vis[mapsize]={0};
    //起点遍历完毕
    vis[start]=1;
    //初始化距离，更新前驱
    for(int i=0;i<mapsize;i++)
    {
        dist[i]=map[start][i];
        if(map[start][i]!=INF&&map[start][i]!=0)
            pre[i]=start;
    }
    
    //循环：寻找下一个节点，遍历此节点，更新距离、前驱
    for(int j=mapsize-1;j>0;j--)
    {
        //寻找下一个节点
        int u=-1,min=INF;
        for(int i=0;i<mapsize;i++)
        {
            if(vis[i]==0&&dist[i]<min)
            {
                u=i;
                min=dist[i];
            }
        }
        //起点与其他节点不连通
        if(u==-1) break;
        //遍历此节点，更新距离、前驱
        for(int i=0;i<mapsize;i++)
        {
            if(map[u][i]!=INF&&dist[u]!=INF&&map[u][i]+dist[u]<dist[i])
            {
                dist[i]=map[u][i]+dist[u];
                pre[i]=u;
            }
        }
        vis[u]=1;
    }
}

//打印路径
void printPath(int pre[],int i)
{
    if(pre[i]==-1)
    {
        printf("%d",i);
        return;
    }
    printPath(pre,pre[i]);
    printf("->%d",i);
}

int main()
{
    int map[mapsize][mapsize]={
        {0,INF,10,INF,30,100},
        {INF,0,5,INF,INF,INF},
        {10,5,0,50,INF,INF},
        {INF,INF,50,0,20,10},
        {30,INF,INF,20,0,60},
        {100,INF,INF,10,60,0},
    };
    int dist[mapsize],pre[mapsize];
    int start=1;

    Dijkstra(map,dist,start,pre);

    for(int i=0;i<mapsize;i++)
    {
        printf("起点%d到%d：距离=%d，路径：",start,i,dist[i]);
        printPath(pre,i);
        printf("\n");
    }
    return 0;
}