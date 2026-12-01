#include <stdio.h>
#include <stdlib.h>

// ==========================================
// 1. 資料結構定義
// ==========================================
typedef struct node {
    int c;          // column index (欄號)
    int v;          // value (數值)
    struct node *n; // next node (指向同列下一個非零點)
} node;

typedef struct {
    node *f; // first node of the list
    node *l; // last node of the list
} list;

typedef struct {
    int m;      // rows (列數)
    int n;      // cols (欄數)
    list *rows; // 指向各列 list 的陣列 (長度 m + 1)
} SpaceMatrix;

// ==========================================
// 2. 基礎配置與記憶體釋放
// ==========================================
SpaceMatrix create_matrix(int m, int n) {
    SpaceMatrix M;
    M.m = m;
    M.n = n;
    M.rows = (list *)malloc((m + 1) * sizeof(list));
    for (int i = 1; i <= m; i++) {
        M.rows[i].f = NULL;
        M.rows[i].l = NULL;
    }
    return M;
}

// 利用尾指標 l，以 O(1) 時間插入節點
void append_node(list *l, int c, int v) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->c = c;
    new_node->v = v;
    new_node->n = NULL;

    if (l->f == NULL) {
        l->f = new_node;
        l->l = new_node;
    } else {
        l->l->n = new_node;
        l->l = new_node;
    }
}

// 釋放矩陣記憶體
void free_matrix(SpaceMatrix *M) {
    if (M->rows == NULL) return;
    for (int i = 1; i <= M->m; i++) {
        node *curr = M->rows[i].f;
        while (curr != NULL) {
            node *temp = curr;
            curr = curr->n;
            free(temp);
        }
    }
    free(M->rows);
    M->rows = NULL;
}

// ==========================================
// 3. 輸入讀取 (Input)
// ==========================================
SpaceMatrix read_matrix() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) {
        SpaceMatrix empty = {0, 0, NULL};
        return empty;
    }
    SpaceMatrix M = create_matrix(m, n);

    for (int i = 1; i <= m; i++) {
        while (1) {
            int c, v;
            scanf("%d", &c);
            if (c == 0) break; // 每列以 0 作為結束標記
            scanf("%d", &v);
            append_node(&M.rows[i], c, v);
        }
    }
    return M;
}

// ==========================================
// 4. 計算記憶體容量 (Memory Amount)
// ==========================================
int get_memory_amount(SpaceMatrix M) {
    // 列標頭 list 陣列：m 個 list，每個有 f 與 l 兩個指標 = 2m 單位
    int total = M.m * 2; 

    for (int i = 1; i <= M.m; i++) {
        node *p = M.rows[i].f;
        while (p != NULL) {
            total += 3; // 每個 node 包含 (c, v, n) 3 個單位
            p = p->n;
        }
    }
    return total;
}

// ==========================================
// 5. 輸出格式 (Regular & List Format)
// ==========================================
void print_regular_format(SpaceMatrix M) {
    printf("--- Regular Format ---\n");
    for (int i = 1; i <= M.m; i++) {
        node *p = M.rows[i].f;
        for (int j = 1; j <= M.n; j++) {
            if (p != NULL && p->c == j) {
                printf("%d ", p->v);
                p = p->n;
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

void print_list_format(SpaceMatrix M) {
    printf("--- List Format ---\n");
    for (int i = 1; i <= M.m; i++) {
        printf("Row %d:", i);
        node *p = M.rows[i].f;
        if (p == NULL) {
            printf(" (empty)");
        } else {
            while (p != NULL) {
                printf(" (col %d: %d)", p->c, p->v);
                p = p->n;
            }
        }
        printf("\n");
    }
    printf("Memory Amount: %d units\n", get_memory_amount(M));
}

void print_matrix(SpaceMatrix M, const char *name) {
    printf("=== Matrix %s ===\n", name);
    print_regular_format(M);
    print_list_format(M);
    printf("\n");
}

// ==========================================
// 6. 矩陣加法 (A + B)
// ==========================================
SpaceMatrix add_matrix(SpaceMatrix A, SpaceMatrix B) {
    if (A.m != B.m || A.n != B.n) {
        printf("Error: Matrix dimensions do not match for addition (%dx%d and %dx%d).\n\n",
               A.m, A.n, B.m, B.n);
        SpaceMatrix err = {0, 0, NULL};
        return err;
    }

    SpaceMatrix C = create_matrix(A.m, A.n);

    for (int i = 1; i <= A.m; i++) {
        node *pA = A.rows[i].f;
        node *pB = B.rows[i].f;

        while (pA != NULL || pB != NULL) {
            if (pA != NULL && (pB == NULL || pA->c < pB->c)) {
                append_node(&C.rows[i], pA->c, pA->v);
                pA = pA->n;
            } else if (pB != NULL && (pA == NULL || pB->c < pA->c)) {
                append_node(&C.rows[i], pB->c, pB->v);
                pB = pB->n;
            } else {
                int sum = pA->v + pB->v;
                if (sum != 0) { // 只有加起來不為 0 才儲存
                    append_node(&C.rows[i], pA->c, sum);
                }
                pA = pA->n;
                pB = pB->n;
            }
        }
    }
    return C;
}

// ==========================================
// 7. 矩陣乘法 (A x B)
// ==========================================
SpaceMatrix multiply_matrix(SpaceMatrix A, SpaceMatrix B) {
    if (A.n != B.m) {
        printf("Error: Matrix dimensions do not match for multiplication (%dx%d and %dx%d).\n\n",
               A.m, A.n, B.m, B.n);
        SpaceMatrix err = {0, 0, NULL};
        return err;
    }

    SpaceMatrix C = create_matrix(A.m, B.n);
    int *row_accum = (int *)calloc(B.n + 1, sizeof(int));

    for (int i = 1; i <= A.m; i++) {
        node *pA = A.rows[i].f;
        if (pA == NULL) continue;

        // 重置當前列的累加陣列
        for (int j = 1; j <= B.n; j++) row_accum[j] = 0;

        // 走訪 A 第 i 列的所有非零元素
        while (pA != NULL) {
            int k = pA->c; // A 的欄位對應 B 的列號
            int valA = pA->v;

            // 直接抓取 B 的第 k 列進行乘法累加 (時間複雜度 O(ln + e))
            node *pB = B.rows[k].f;
            while (pB != NULL) {
                row_accum[pB->c] += valA * pB->v;
                pB = pB->n;
            }
            pA = pA->n;
        }

        // 將非零計算結果寫入 C
        for (int j = 1; j <= B.n; j++) {
            if (row_accum[j] != 0) {
                append_node(&C.rows[i], j, row_accum[j]);
            }
        }
    }

    free(row_accum);
    return C;
}

// ==========================================
// 8. 主程式 (Main Program)
// ==========================================
int main() {
    // 宣告 SpaceMatrix A, B
    SpaceMatrix A, B;

    // 1. 讀取矩陣 A 與 B
    A = read_matrix();
    B = read_matrix();

    // 2. 印出原始矩陣 A 與 B 的兩階段格式與記憶體容量
    print_matrix(A, "A");
    print_matrix(B, "B");

    // 3. 計算並印出 A + B
    printf("=== Operation: A + B ===\n");
    SpaceMatrix C = add_matrix(A, B);
    if (C.rows != NULL) {
        print_matrix(C, "A + B");
        free_matrix(&C);
    }

    // 4. 計算並印出 A x B
    printf("=== Operation: A x B ===\n");
    SpaceMatrix D = multiply_matrix(A, B);
    if (D.rows != NULL) {
        print_matrix(D, "A x B");
        free_matrix(&D);
    }

    // 5. 釋放 A 與 B 記憶體
    free_matrix(&A);
    free_matrix(&B);

    return 0;
}