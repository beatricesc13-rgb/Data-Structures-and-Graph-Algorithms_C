
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// =========================================================================
// 1. 自行實作的資料結構 (Data Structures)
// 依作業規範置於程式最前端
// =========================================================================

// 線段樹資料結構：空間複雜度 O(n)
typedef struct {
    int *tree;      // 線段樹陣列 (大小為 4 * n)
    int n;          // 原始陣列長度
} SegmentTree;

// =========================================================================
// 2. 線段樹核心演算法 (Segment Tree Algorithms)
// =========================================================================

// 分配記憶體與初始化線段樹
SegmentTree* create_segment_tree(int n) {
    SegmentTree *st = (SegmentTree*)malloc(sizeof(SegmentTree));
    st->n = n;
    // 線段樹空間通常配置 4 * n 格，空間複雜度為 O(n)
    st->tree = (int*)malloc(sizeof(int) * (4 * n));
    return st;
}

// 釋放線段樹記憶體
void free_segment_tree(SegmentTree *st) {
    if (st) {
        free(st->tree);
        free(st);
    }
}

// 內部遞迴建樹函式：時間複雜度 O(n)
void build_tree(SegmentTree *st, const int *arr, int node, int start, int end) {
    if (start == end) {
        // 葉子節點：代表單一元素 x[start]
        st->tree[node] = arr[start];
        return;
    }
    int mid = start + (end - start) / 2;
    int left_node = 2 * node;
    int right_node = 2 * node + 1;

    // 遞迴建構左子樹與右子樹
    build_tree(st, arr, left_node, start, mid);
    build_tree(st, arr, right_node, mid + 1, end);

    // 當前節點的最大值等於左右子樹最大值之較大者
    st->tree[node] = (st->tree[left_node] > st->tree[right_node]) ? 
                      st->tree[left_node] : st->tree[right_node];
}

// 內部遞迴區間最大值查詢 (RMQ)：時間複雜度 O(log n)
int query_tree(const SegmentTree *st, int node, int start, int end, int l, int r) {
    // 情況 1: 查詢區間完全覆蓋當前區間 -> 直接回傳當前節點值
    if (l <= start && end <= r) {
        return st->tree[node];
    }

    int mid = start + (end - start) / 2;
    int left_node = 2 * node;
    int right_node = 2 * node + 1;

    // 情況 2: 查詢區間只落在左半邊
    if (r <= mid) {
        return query_tree(st, left_node, start, mid, l, r);
    }
    // 情況 3: 查詢區間只落在右半邊
    if (l > mid) {
        return query_tree(st, right_node, mid + 1, end, l, r);
    }

    // 情況 4: 查詢區間跨越左右兩邊
    int left_max = query_tree(st, left_node, start, mid, l, r);
    int right_max = query_tree(st, right_node, mid + 1, end, l, r);
    return (left_max > right_max) ? left_max : right_max;
}

// 對外公開介面：區間查詢 (1-based 索引轉換)
int segtree_query(const SegmentTree *st, int l, int r) {
    return query_tree(st, 1, 1, st->n, l, r);
}

// =========================================================================
// 3. 直觀做法 (Straightforward Method) - 用於驗證與效能比對
// 時間複雜度 O(r - l + 1)
// =========================================================================

int straightforward_query(const int *arr, int l, int r) {
    int max_val = arr[l];
    for (int i = l + 1; i <= r; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }
    return max_val;
}

// =========================================================================
// 4. 主程式 (測試數據生成、正確性驗證與執行時間比對)
// =========================================================================

int main() {
    srand((unsigned int)time(NULL));

    // 設定測試參數 (n: 陣列長度, m: 查詢次數)
    int n = 100000; // 可修改為 100, 200, ..., 100000 進行實驗
    int m = 50000;  // 查詢數量

    printf("=== Segment Tree Assignment Test ===\n");
    printf("Array Size (n) = %d, Number of Queries (m) = %d\n\n", n, m);

    // 1. 配置與生成陣列資料 x1, x2, ..., xn (使用 1-based index)
    int *x = (int*)malloc(sizeof(int) * (n + 1));
    for (int i = 1; i <= n; i++) {
        x[i] = rand() % 1000000; // 隨機生成數據
    }

    // 2. 隨機生成 m 個查詢對 (l_j, r_j)
    typedef struct { int l, r; } Query;
    Query *queries = (Query*)malloc(sizeof(Query) * m);
    for (int j = 0; j < m; j++) {
        int a = 1 + rand() % n;
        int b = 1 + rand() % n;
        queries[j].l = (a < b) ? a : b;
        queries[j].r = (a < b) ? b : a;
    }

    // 3. 測試線段樹做法 (Segment Tree)
    clock_t start_time = clock();

    SegmentTree *st = create_segment_tree(n);
    build_tree(st, x, 1, 1, n); // 線性時間 O(n) 建樹

    int *st_results = (int*)malloc(sizeof(int) * m);
    for (int j = 0; j < m; j++) {
        st_results[j] = segtree_query(st, queries[j].l, queries[j].r); // O(log n) 查詢
    }

    clock_t end_time = clock();
    double st_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // 4. 測試直觀作法 (Straightforward Method)
    start_time = clock();

    int *sf_results = (int*)malloc(sizeof(int) * m);
    for (int j = 0; j < m; j++) {
        sf_results[j] = straightforward_query(x, queries[j].l, queries[j].r);
    }

    end_time = clock();
    double sf_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // 5. 正確性驗證 (Correctness Verification)
    bool is_correct = true;
    for (int j = 0; j < m; j++) {
        if (st_results[j] != sf_results[j]) {
            printf("Verification FAILED at query %d (%d, %d): ST=%d, SF=%d\n",
                   j, queries[j].l, queries[j].r, st_results[j], sf_results[j]);
            is_correct = false; // [4]
            break;
        }
    }

    if (is_correct) {
        printf("[Verification PASSED] All %d query outputs are 100%% identical!\n\n", m);
    }

    // 6. 效能對比輸出 (Performance Comparison)
    printf("=== Performance Evaluation ===\n");
    printf("Segment Tree Total Time  : %.6f seconds\n", st_time);
    printf("Straightforward Method   : %.6f seconds\n", sf_time);
    if (st_time > 0) {
        printf("Speedup Factor           : %.2fx faster!\n", sf_time / st_time);
    }

    // 釋放記憶體
    free(x);
    free(queries);
    free(st_results);
    free(sf_results);
    free_segment_tree(st);

    return 0;
}


