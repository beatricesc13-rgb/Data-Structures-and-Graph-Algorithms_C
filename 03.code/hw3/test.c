#include <stdio.h>
#include <stdbool.h>


#define MAX_M 100
#define MAX_N 100
// 1. 定義座標點結構
typedef struct {
    int r, c;
} Point;

typedef struct {
    // int data[5];
    Point data[MAX_M * MAX_N];
    int front;   // 最前面的人在哪個位置
    int rear;    // 最後面的人在哪個位置
} Queue;


void initQueue(Queue* q) {
    q->front = 0;
    q->rear = 0;
}

void enqueue(Queue *q, Point p) {
    if (q->rear == 5) {
    printf("Queue is full\n");
    return;
    }   
    q->data[q->rear] = p;
    q->rear++;
}
Point dequeue(Queue* q) {
    return q->data[q->front++];
}


// 迷宮地圖與歷程紀錄
char maze[MAX_M + 1][MAX_N + 1];
bool visited[MAX_M + 1][MAX_N + 1];
Point parent[MAX_M + 1][MAX_N + 1]; // 記錄每個格子的前導節點，用於回溯路徑

int main(void) {
    int m, n;
    // 讀取迷宮維度 m x n
    if (scanf("%d %d", &m, &n) != 2) return 0;

    // 初始化迷宮：預設全為空地 '0'
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            maze[i][j] = '0';
            visited[i][j] = false;
            printf("%c ", maze[i][j]);
        }
        printf("\n");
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


    // Queue q;
    // initQueue(&q);

    // enqueue(&q, 10);
    // enqueue(&q, 20);
    // enqueue(&q, 30);
    // enqueue(&q, 40);
    // enqueue(&q, 50);
    // enqueue(&q, 60);
    // Point p = {3, 4};

    // enqueue(&q, p);




    // printf("%d %d\n", q.front, q.rear); // 0 3

    // printf("Queue: ");
    // for (int i = q.front; i < q.rear; i++) {
    //     printf("%d : ", i);
    //     printf("(%d,%d) ", q.data[i].r, q.data[i].c);
    // }
    // printf("\n");


    return 0;

}

