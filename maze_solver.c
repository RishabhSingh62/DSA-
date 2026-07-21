#include <stdio.h>
#include <string.h>

#define MAXSIZE 20

int maze[MAXSIZE][MAXSIZE];
int visited[MAXSIZE][MAXSIZE];
int parentR[MAXSIZE][MAXSIZE], parentC[MAXSIZE][MAXSIZE];
int ROWS, COLS;

int dr[] = {-1, 1, 0, 0};  // up, down, left, right
int dc[] = {0, 0, -1, 1};

typedef struct {
    int r, c;
} Cell;

int isValid(int r, int c) {
    return (r >= 0 && r < ROWS && c >= 0 && c < COLS && maze[r][c] == 0 && !visited[r][c]);
}

void inputMaze() {
    printf("Enter number of rows and columns: ");
    scanf("%d %d", &ROWS, &COLS);

    printf("Enter maze grid (0 = path, 1 = wall), row by row:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            scanf("%d", &maze[i][j]);
        }
    }
}

void printMaze() {
    printf("\nMaze (# = wall, . = path):\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++)
            printf("%c ", maze[i][j] == 1 ? '#' : '.');
        printf("\n");
    }
}

void printPath(int startR, int startC, int endR, int endC) {
    char display[MAXSIZE][MAXSIZE];
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            display[i][j] = maze[i][j] == 1 ? '#' : '.';

    int r = endR, c = endC;
    int pathLen = 0;
    while (!(r == startR && c == startC)) {
        display[r][c] = '*';
        int pr = parentR[r][c], pc = parentC[r][c];
        r = pr; c = pc;
        pathLen++;
    }
    display[startR][startC] = '*';
    pathLen++;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++)
            printf("%c ", display[i][j]);
        printf("\n");
    }
    printf("Path length: %d\n", pathLen);
}

// ---------- BFS ----------
void bfs(int startR, int startC, int endR, int endC) {
    memset(visited, 0, sizeof(visited));
    Cell queue[MAXSIZE * MAXSIZE];
    int front = 0, rear = 0;

    queue[rear++] = (Cell){startR, startC};
    visited[startR][startC] = 1;
    parentR[startR][startC] = -1;
    parentC[startR][startC] = -1;

    int found = 0;

    while (front < rear) {
        Cell current = queue[front++];

        if (current.r == endR && current.c == endC) {
            found = 1;
            break;
        }

        for (int i = 0; i < 4; i++) {
            int nr = current.r + dr[i];
            int nc = current.c + dc[i];

            if (isValid(nr, nc)) {
                visited[nr][nc] = 1;
                parentR[nr][nc] = current.r;
                parentC[nr][nc] = current.c;
                queue[rear++] = (Cell){nr, nc};
            }
        }
    }

    if (found) {
        printf("\nBFS: Path found!\n");
        printPath(startR, startC, endR, endC);
    } else {
        printf("\nBFS: No path found.\n");
    }
}

// ---------- DFS ----------
void dfs(int startR, int startC, int endR, int endC) {
    memset(visited, 0, sizeof(visited));
    Cell stack[MAXSIZE * MAXSIZE];
    int top = -1;

    stack[++top] = (Cell){startR, startC};
    visited[startR][startC] = 1;
    parentR[startR][startC] = -1;
    parentC[startR][startC] = -1;

    int found = 0;

    while (top >= 0) {
        Cell current = stack[top--];

        if (current.r == endR && current.c == endC) {
            found = 1;
            break;
        }

        for (int i = 0; i < 4; i++) {
            int nr = current.r + dr[i];
            int nc = current.c + dc[i];

            if (isValid(nr, nc)) {
                visited[nr][nc] = 1;
                parentR[nr][nc] = current.r;
                parentC[nr][nc] = current.c;
                stack[++top] = (Cell){nr, nc};
            }
        }
    }

    if (found) {
        printf("\nDFS: Path found!\n");
        printPath(startR, startC, endR, endC);
    } else {
        printf("\nDFS: No path found.\n");
    }
}

// ---------- Main ----------
int main() {
    int startR, startC, endR, endC;

    inputMaze();
    printMaze();

    printf("\nEnter start position (row col): ");
    scanf("%d %d", &startR, &startC);

    printf("Enter end position (row col): ");
    scanf("%d %d", &endR, &endC);

    if (maze[startR][startC] == 1 || maze[endR][endC] == 1) {
        printf("\nError: Start or End point is a wall (1). Try again.\n");
        return 1;
    }

    bfs(startR, startC, endR, endC);
    dfs(startR, startC, endR, endC);

    return 0;
}