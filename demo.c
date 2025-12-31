#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX 9
#define INF 9999

struct Node {
    int x, y;
    char name[25];
    char shortname[15];
};


void strToUpper(char s[]) {
    int i;
    for (i = 0; s[i] != '\0'; i++)
        s[i] = toupper((unsigned char)s[i]);
}

int minDistance(int dist[], int visited[]) {
    int min = INF, min_index = -1, i;
    for (i = 0; i < MAX; i++) {
        if (!visited[i] && dist[i] <= min) {
            min = dist[i];
            min_index = i;
        }
    }
    return min_index;
}

void dijkstra(int graph[MAX][MAX], int src, int pred[], int dist[]) {
    int visited[MAX], i, v, count, u;
    for (i = 0; i < MAX; i++) {
        dist[i] = INF;
        pred[i] = -1;
        visited[i] = 0;
    }
    dist[src] = 0;

    for (count = 0; count < MAX - 1; count++) {
        u = minDistance(dist, visited);
        if (u == -1) break;
        visited[u] = 1;
        for (v = 0; v < MAX; v++) {
            if (!visited[v] && graph[u][v] != 0 && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                pred[v] = u;
            }
        }
    }
}

int findIndex(struct Node place[], char name[]) {
    char tmpName[30], tmpFull[30], tmpShort[30];
    int i;
    strcpy(tmpName, name);
    strToUpper(tmpName);
    for (i = 0; i < MAX; i++) {
        strcpy(tmpFull, place[i].name);
        strcpy(tmpShort, place[i].shortname);
        strToUpper(tmpFull);
        strToUpper(tmpShort);
        if (strstr(tmpFull, tmpName) != NULL || strstr(tmpShort, tmpName) != NULL)
            return i;
    }
    return -1;
}

const char* getTurnDirection(int fromX, int fromY, int toX, int toY) {
    int dx = toX - fromX;
    int dy = toY - fromY;

    if (abs(dx) < 40 && dy != 0)
        return "go straight";

    if (abs(dy) < 40 && dx != 0)
        return "go straight";

  
    if ((dx > 0 && dy < 0) || (dx > 0 && dy > 0))
        return "turn right";

    
    if ((dx < 0 && dy < 0) || (dx < 0 && dy > 0))
        return "turn left";


    return "go straight";
}

void printDirections(int graph[MAX][MAX], struct Node place[], int pred[], int src, int dest) {
    int path[MAX], j = 0, temp = dest, total = 0, i, k;
    while (temp != -1) {
        path[j++] = temp;
        temp = pred[temp];
    }

    printf("\nDirections from %s to %s:\n", place[src].name, place[dest].name);
    for (i = j - 1; i > 0; i--) {
        int from = path[i];
        int to = path[i - 1];
        const char *turn = getTurnDirection(place[from].x, place[from].y, place[to].x, place[to].y);
        printf("From %s, %s %d mts to %s.\n", place[from].name, turn, graph[from][to], place[to].name);
        total += graph[from][to];
    }
    printf("Total Distance: %d mts\n", total);
    printf("\nRoute: ");
    for (k = j - 1; k >= 0; k--) {
        printf("%s", place[path[k]].shortname);
        if (k != 0) printf(" -> ");
    }
    printf("\n");
}

void main() {
    int gd = DETECT, gm;
    struct Node place[MAX];
    int graph[MAX][MAX];
    int pred[MAX], dist[MAX];
    char srcName[40], destName[40];
    int src, dest, i;

   
    int tmpGraph[MAX][MAX] = {
        {0,120,0,0,0,0,120,0,0},
        {120,0,100,0,0,0,0,0,0},
        {0,100,0,150,0,0,0,0,0},
        {0,0,150,0,90,0,0,0,0},
        {0,0,0,90,0,110,0,120,0},
        {0,0,0,0,110,0,130,0,80},
        {120,0,0,0,0,130,0,0,100},
        {0,0,0,0,120,0,0,0,0},
        {0,0,0,0,0,80,100,0,0}
    };

    
    place[0].x=150; place[0].y=300; strcpy(place[0].name,"ICT Bhavan"); strcpy(place[0].shortname,"ICT");
    place[1].x=300; place[1].y=200; strcpy(place[1].name,"Cotton Bhavan"); strcpy(place[1].shortname,"COTTON");
    place[2].x=500; place[2].y=150; strcpy(place[2].name,"CV Raman"); strcpy(place[2].shortname,"CV");
    place[3].x=650; place[3].y=250; strcpy(place[3].name,"Admin Block"); strcpy(place[3].shortname,"ADMIN");
    place[4].x=550; place[4].y=350; strcpy(place[4].name,"KRC"); strcpy(place[4].shortname,"KRC");
    place[5].x=350; place[5].y=400; strcpy(place[5].name,"Teresa Park"); strcpy(place[5].shortname,"TERESA");
    place[6].x=200; place[6].y=450; strcpy(place[6].name,"Gandhi Park"); strcpy(place[6].shortname,"GANDHI");
    place[7].x=700; place[7].y=400; strcpy(place[7].name,"Coke Station"); strcpy(place[7].shortname,"COKE");
    place[8].x=450; place[8].y=500; strcpy(place[8].name,"Central Parking"); strcpy(place[8].shortname,"PARKING");

    for (i=0;i<MAX;i++){
        int j;
        for (j=0;j<MAX;j++)
            graph[i][j]=tmpGraph[i][j];
    }

    clrscr();
    printf("Available places:\n");
    for (i=0;i<MAX;i++)
        printf("- %s (%s)\n", place[i].name, place[i].shortname);

    printf("\nEnter current location: ");
    gets(srcName);
    printf("Enter destination: ");
    gets(destName);

    src = findIndex(place, srcName);
    dest = findIndex(place, destName);

    if (src == -1 || dest == -1) {
        printf("\nInvalid place name! Please check spelling.\n");
        getch();
        return;
    }

    dijkstra(graph, src, pred, dist);

    
    initgraph(&gd, &gm, "C:\\Turboc3\\BGI");
    setcolor(WHITE);
    outtextxy(100,40,"Campus Route Visualization - Dijkstra");
    settextstyle(2,0,5);

    for (i=0;i<MAX;i++){
        setcolor(WHITE);
        circle(place[i].x,place[i].y,25);
        outtextxy(place[i].x-40,place[i].y-40,place[i].shortname);
    }

    setcolor(YELLOW);
    line(place[0].x,place[0].y,place[1].x,place[1].y);
    line(place[1].x,place[1].y,place[2].x,place[2].y);
    line(place[2].x,place[2].y,place[3].x,place[3].y);
    line(place[3].x,place[3].y,place[4].x,place[4].y);
    line(place[4].x,place[4].y,place[5].x,place[5].y);
    line(place[5].x,place[5].y,place[6].x,place[6].y);
    line(place[5].x,place[5].y,place[8].x,place[8].y);
    line(place[4].x,place[4].y,place[7].x,place[7].y);
    line(place[6].x,place[6].y,place[8].x,place[8].y);

    
    setcolor(RED);
    {
        int path[MAX], pj=0, t=dest,a,b;
        while(t!=-1){ path[pj++]=t; t=pred[t]; }
        for(i=pj-1;i>0;i--){
            a=path[i]; b=path[i-1];
            line(place[a].x,place[a].y,place[b].x,place[b].y);
        }
    }

    setcolor(LIGHTGREEN);
    outtextxy(40,520,"Shortest path (red) & directions in console.");

    
    printDirections(graph, place, pred, src, dest);

    getch();
    closegraph();
}