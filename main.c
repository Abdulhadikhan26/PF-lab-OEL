#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3
#define MAX 20000

// BFS queue
int queue[MAX][SIZE][SIZE];
int parent[MAX];       // parent index for backtracking
int front = 0, rear = 0, vcount = 0;

// Visited states
int visited[MAX][SIZE][SIZE];

// Goal state
int goal[3][3] = {
    {1,2,3},
    {4,5,6},
    {7,8,0}
};

/* ---------- BASIC FUNCTIONS ---------- */
void copy(int a[3][3], int b[3][3]) {
    for(int i=0;i<SIZE;i++)
        for(int j=0;j<SIZE;j++)
            b[i][j] = a[i][j];
}

int same(int a[3][3], int b[3][3]) {
    for(int i=0;i<SIZE;i++)
        for(int j=0;j<SIZE;j++)
            if(a[i][j] != b[i][j])
                return 0;
    return 1;
}

int isVisited(int a[3][3]) {
    for(int i=0;i<vcount;i++)
        if(same(a, visited[i]))
            return 1;
    return 0;
}

void markVisited(int a[3][3]) {
    copy(a, visited[vcount++]);
}

void print(int a[3][3]) {
    for(int i=0;i<SIZE;i++) {
        for(int j=0;j<SIZE;j++)
            printf("%d ", a[i][j]);
        printf("\n");
    }
    printf("\n");
}

/* ---------- EASY SOLVABLE PUZZLE ---------- */
void generateEasyPuzzle(int a[3][3]) {
    copy(goal, a);
    int x = 2, y = 2;
    srand(time(0));

    for(int i=0;i<5;i++) {
        int m = rand() % 4;
        if(m==0 && x>0) { a[x][y]=a[x-1][y]; a[x-1][y]=0; x--; }
        if(m==1 && x<2) { a[x][y]=a[x+1][y]; a[x+1][y]=0; x++; }
        if(m==2 && y>0) { a[x][y]=a[x][y-1]; a[x][y-1]=0; y--; }
        if(m==3 && y<2) { a[x][y]=a[x][y+1]; a[x][y+1]=0; y++; }
    }
}

/* ---------- INPUT VALIDATION ---------- */
int isValidPuzzle(int a[3][3]) {
    int count[9] = {0};
    for(int i=0;i<SIZE;i++)
        for(int j=0;j<SIZE;j++)
            if(a[i][j]<0 || a[i][j]>8)
                return 0;
            else
                count[a[i][j]]++;
    for(int i=0;i<9;i++)
        if(count[i] != 1) return 0;
    return 1;
}

/* ---------- SOLVABILITY CHECK ---------- */
int isSolvable(int a[3][3]) {
    int arr[9];
    int k=0, inv=0;
    for(int i=0;i<SIZE;i++)
        for(int j=0;j<SIZE;j++)
            arr[k++] = a[i][j];

    for(int i=0;i<9;i++)
        for(int j=i+1;j<9;j++)
            if(arr[i] && arr[j] && arr[i]>arr[j])
                inv++;

    return (inv % 2 == 0);
}

/* ---------- BFS with parent tracking ---------- */
void bfs(int start[3][3]) {
    front = rear = vcount = 0;
    copy(start, queue[rear]);
    parent[rear++] = -1;
    markVisited(start);

    int found = -1;

    while(front < rear) {
        int cur[3][3];
        copy(queue[front], cur);

        if(same(cur, goal)) {
            found = front;
            break;
        }

        int x, y;
        for(int i=0;i<SIZE;i++)
            for(int j=0;j<SIZE;j++)
                if(cur[i][j]==0) { x=i; y=j; }

        int dx[4]={-1,1,0,0};
        int dy[4]={0,0,-1,1};

        for(int k=0;k<4;k++) {
            int nx = x + dx[k];
            int ny = y + dy[k];

            if(nx>=0 && nx<SIZE && ny>=0 && ny<SIZE) {
                int temp[3][3];
                copy(cur, temp);
                temp[x][y] = temp[nx][ny];
                temp[nx][ny] = 0;

                if(!isVisited(temp)) {
                    markVisited(temp);
                    copy(temp, queue[rear]);
                    parent[rear++] = front; // store parent index
                }
            }
        }
        front++;
    }

    if(found == -1) {
        printf("âŒ No solution found.\n");
        return;
    }

    // Backtrack solution path
    int path[MAX], steps=0;
    int idx = found;
    while(idx != -1) {
        path[steps++] = idx;
        idx = parent[idx];
    }

    printf("âœ… Solution found in %d steps!\n\n", steps-1);

    // Print path from start -> goal
    for(int i=steps-1;i>=0;i--) {
        printf("Step %d:\n", steps-1-i);
        print(queue[path[i]]);
    }
}

/* ---------- MAIN ---------- */
int main() {
    int start[3][3];
    int choice;

    printf("Choose puzzle input method:\n");
    printf("1. Generate EASY random puzzle\n");
    printf("2. Enter puzzle manually\n");
    printf("Enter choice (1 or 2): ");
    scanf("%d", &choice);

    if(choice == 1) {
        generateEasyPuzzle(start);
    } else if(choice == 2) {
        printf("Enter the puzzle numbers row by row (use 0 for empty space):\n");
        for(int i=0;i<SIZE;i++)
            for(int j=0;j<SIZE;j++)
                scanf("%d", &start[i][j]);

        if(!isValidPuzzle(start)) {
            printf("âŒ Invalid puzzle! Numbers 0-8 must appear exactly once.\n");
            return 0;
        }

        if(!isSolvable(start)) {
            printf("âŒ This puzzle is unsolvable. Try a different one.\n");
            return 0;
        }
    } else {
        printf("Invalid choice. Exiting.\n");
        return 0;
    }

    printf("\nInitial Puzzle:\n");
    print(start);

    bfs(start);

    return 0;
}
