#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_M 100
#define MAX_N 100
int step[MAX_M + 1][MAX_N + 1]; // 路徑編號,0 表示不在路徑上
// 1. 定義座標點結構
typedef struct {
    int r, c;
} Point;

// 2. 自訂 Queue 資料結構
typedef struct {
    Point data[MAX_M * MAX_N];
    int front;
    int rear;
} Queue;

void initQueue(Queue* q) {
    q->front = 0;
    q->rear = 0;
}

bool isEmpty(Queue* q) {
    return q->front == q->rear;
}

void enqueue(Queue* q, Point p) {
    q->data[q->rear++] = p;
}

Point dequeue(Queue* q) {
    return q->data[q->front++];
}

// 迷宮地圖與歷程紀錄
char maze[MAX_M + 1][MAX_N + 1];
bool visited[MAX_M + 1][MAX_N + 1];
Point parent[MAX_M + 1][MAX_N + 1]; // 記錄每個格子的前導節點，用於回溯路徑

// 上、下、左、右 四個方向的列與欄偏移量
int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

int main() {
    int m, n;
    // 讀取迷宮維度 m x n
    if (scanf("%d %d", &m, &n) != 2) return 0;

    // 初始化迷宮：預設全為空地 '0'
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            maze[i][j] = '0';
            visited[i][j] = false;
        }
    }

    Point start = {-1, -1}, dest = {-1, -1};

    // 讀取稀疏矩陣格式輸入：逐列讀取非 0 格子，遇到 0 代表該列結束
    for (int i = 1; i <= m; i++) {
        int col;
        while (scanf("%d", &col) == 1 && col != 0) {
            char type;
            scanf(" %c", &type);
            maze[i][col] = type;
            
            if (type == 's') start = (Point){i, col};
            if (type == 't') dest = (Point){i, col};
        }
    }

    // 初始化 Queue 並放入起點
    Queue q;
    initQueue(&q);
    enqueue(&q, start);
    visited[start.r][start.c] = true;

    bool found = false;

    // 執行 BFS 最短路徑搜尋
    while (!isEmpty(&q)) {
        Point curr = dequeue(&q);

        // 到達終點
        if (curr.r == dest.r && curr.c == dest.c) {
            found = true;
            break;
        }

        printf("curr = (%d, %d)\n", curr.r, curr.c);
        // 嘗試往上下左右 4 個方向移動
        for (int i = 0; i < 4; i++) {
            int nr = curr.r + dr[i];
            int nc = curr.c + dc[i];
            printf("dr[%d]=%d,curr.r %d nr %d\n", i, dr[i], curr.r, nr);
            printf("dc[%d]=%d,curr.c %d nc %d\n", i, dc[i], curr.c, nc);

            // 檢查邊界條件、是否已造訪過、以及是否為障礙物 'x'
            if (nr >= 1 && nr <= m && nc >= 1 && nc <= n) {
                if (!visited[nr][nc] && maze[nr][nc] != 'x') {
                    visited[nr][nc] = true;
                    parent[nr][nc] = curr; // 記錄從哪個格子走過來的
                    enqueue(&q, (Point){nr, nc});
                    printf("visited[%d][%d] = true\n", nr, nc);
                    printf("parent[%d][%d] = (%d, %d)\n", nr, nc, curr.r, curr.c);
                    printf("Enqueued: (%d, %d)\n", nr, nc);
                }
                printf("visited[%d][%d] = False\n", nr, nc);
                printf("parent[%d][%d] = (%d, %d)\n", nr, nc, curr.r, curr.c);
                printf("Enqueued: (%d, %d)\n", nr, nc);
            }
        }
    }

    // 印出搜尋結果
        // 印出搜尋結果
    if (found) {
        // 從終點往回推尋找完整路徑
        static Point path[MAX_M * MAX_N];   // 改成 static,避免日後放大尺寸時堆疊溢位
        int pathLen = 0;
        Point curr = dest;

        while (curr.r != start.r || curr.c != start.c) {
            path[pathLen++] = curr;
            curr = parent[curr.r][curr.c];
        }
        path[pathLen++] = start;

        // (1) 座標序列輸出:起點 -> 終點
        printf("Shortest Path:\n");
        for (int i = pathLen - 1; i >= 0; i--) {
            printf("(%d, %d)", path[i].r, path[i].c);
        }
        printf("\n\n");

        // (2) 矩形矩陣輸出
        // path[pathLen-1] 是 s,path[0] 是 t,中間的格子依序編號 1, 2, 3...
        for (int i = pathLen - 2; i >= 1; i--) {
            step[path[i].r][path[i].c] = pathLen - 1 - i;
        }

        printf("Path in maze:\n");
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (step[i][j] > 0) {
                    // 路徑上的格子:用紅色粗體顯示步驟編號
                    printf("\033[1;31m%3d\033[0m", step[i][j]);
                } else if (maze[i][j] == 's' || maze[i][j] == 't') {
                    // 起點與終點:用綠色粗體顯示
                    printf("\033[1;32m%3c\033[0m", maze[i][j]);
                } else {
                    printf("%3c", maze[i][j]);
                }
            }
            printf("\n");
        }
    } else {
        printf("No path found!\n");
    }

    return 0;
}




