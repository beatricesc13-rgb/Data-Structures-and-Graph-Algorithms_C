// Author: Tzu-Ling Kuo
// Date: 2026/10/28

#include <stdio.h>
#include <stdlib.h>

// 資料結構定義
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
    list *rows; // 指向各列 list 的陣列的指標 (長度 m + 1)
} SpaceMatrix;


void print_matrix(const SpaceMatrix *M) {
    for (int i = 1; i <= M->m; i++) {
        for (int j = 1; j <= M->n; j++) {
            int value = 0;

            // 在第 i 列尋找欄號為 j 的節點
            for (node *p = M->rows[i].f; p != NULL; p = p->n) {
                if (p->c == j) {
                    value = p->v;
                    break;
                }
            }

            printf("%d ", value);
        }
        printf("\n");
    }
}

void free_matrix(SpaceMatrix *M) {
    if (M == NULL || M->rows == NULL) {
        return;
    }

    for (int i = 1; i <= M->m; i++) {
        node *current = M->rows[i].f;
        while (current != NULL) {
            node *next = current->n;
            free(current);
            current = next;
        }
    }

    free(M->rows);
    M->rows = NULL;
}
// 建立輸入的矩陣長啥樣
int matrix(int m, int n, SpaceMatrix *M) {
    M->m = m;
    M->n = n;
    M->rows = calloc((size_t)m + 1, sizeof *M->rows);
    if (M->rows == NULL) {
        fprintf(stderr, "記憶體配置失敗。\n");
        return 0;
    }

    for (int i = 1; i <= m; i++) {
        int previous_column = 0;

        while (1) {
            int c;
            int v;
            if (scanf("%d", &c) != 1) {
                fprintf(stderr, "輸入錯誤：欄號必須是整數。\n");
                free_matrix(M);
                return 0;
            }
            if (c == 0) {
                break;
            }
            if (c < 1 || c > n || c <= previous_column) {
                fprintf(stderr, "欄號必須介於 1 到 %d，且依遞增順序輸入。\n", n);
                free_matrix(M);
                return 0;
            }
            if (scanf("%d", &v) != 1) {
                fprintf(stderr, "輸入錯誤：元素值必須是整數。\n");
                free_matrix(M);
                return 0;
            }
            previous_column = c;

            if (v == 0) {
                continue;
            }

            node *new_node = malloc(sizeof *new_node);
            if (new_node == NULL) {
                fprintf(stderr, "記憶體配置失敗。\n");
                free_matrix(M);
                return 0;
            }

            new_node->c = c;
            new_node->v = v;
            new_node->n = NULL;

            if (M->rows[i].f == NULL) {
                M->rows[i].f = new_node;
            } else {
                M->rows[i].l->n = new_node;
            }
            M->rows[i].l = new_node;
        }
    }
    return 1;
}

//矩陣加法 (A + B)
int add_matrix(SpaceMatrix *M1, SpaceMatrix *M2) {
    if (M1->m != M2->m || M1->n != M2->n) {
        printf("矩陣加法無法進行，因為矩陣的維度不匹配。\n");
        return 0;
    }

    SpaceMatrix C = {0, 0, NULL}; // 用於存儲結果的矩陣

    C.m = M1->m;
    C.n = M1->n;
    C.rows = calloc((size_t)C.m + 1, sizeof *C.rows);
    if (C.rows == NULL) {
        fprintf(stderr, "記憶體配置失敗。\n");
        return 0;
    }

    printf("矩陣加法結果 (A + B)：\n");
    printf("1.Regular format\n");
    for (int i = 1; i <= M1->m; i++) {
        for (int j = 1; j <= M1->n; j++) {
            int value = 0;
            // 在第 i 列尋找欄號為 j 的節點
            for (node *p = M1->rows[i].f; p != NULL; p = p->n) {
                if (p->c == j) value += p->v;
                }
            for (node *q = M2->rows[i].f; q != NULL; q = q->n) {        
                if (q->c == j) value += q->v;
                }
            // C矩陣中只存儲非零元素
            if (value != 0) {
                node *new_node = malloc(sizeof *new_node);
                if (new_node == NULL) {
                    fprintf(stderr, "記憶體配置失敗。\n");
                    free_matrix(&C);
                    return 0;
                }

                new_node->c = j;
                new_node->v = value;
                new_node->n = NULL;

                if (C.rows[i].f == NULL) {
                    C.rows[i].f = new_node;
                } else {
                    C.rows[i].l->n = new_node;
                }
                C.rows[i].l = new_node;
            }
            printf("%d ", value);
        }
        printf("\n");
    }
    printf("2.List format\n");
    int m_size = 0;
    for(int i =1; i<=C.m; i++){
        printf("row: %d \n",i);
        for (node *p = C.rows[i].f; p != NULL; p = p->n) {
            printf("column: %d, value: %d\n", p->c, p->v);    
            m_size++;
        }
    }
    printf("Memory Amount: %d\n", m_size*3); // 每個節點包含三個整數 (c, v, n)大小皆為1
    free_matrix(&C);
    return 1;
}


int multiple_matrix(SpaceMatrix *M1, SpaceMatrix *M2) {
    if (M1->n != M2->m) {
        printf("矩陣乘法無法進行，因為 A 的欄數不等於 B 的列數。\n");
        return 0;
    }

    SpaceMatrix C = {0, 0, NULL}; // 用於存儲結果的矩陣

    C.m = M1->m;
    C.n = M2->n;
    C.rows = calloc((size_t)C.m + 1, sizeof *C.rows);
    if (C.rows == NULL) {
        fprintf(stderr, "記憶體配置失敗。\n");
        return 0;
    }

    printf("矩陣乘法結果 (A x B)，結果維度：%d x %d\n", C.m, C.n);
    printf("1.Regular format\n");
    for (int i = 1; i <= M1->m; i++) {
        for (int j = 1; j <= M2->n; j++) {
            int value = 0;

            /* A[i][k] * B[k][j]，k 是兩矩陣相乘的共同維度 */
            for (node *p2 = M1->rows[i].f; p2 != NULL; p2 = p2->n) {
                int k = p2->c;
                for (node *q2 = M2->rows[k].f; q2 != NULL; q2 = q2->n) {
                    if (q2->c == j) {
                        value += p2->v * q2->v;
                        break;
                    }
                }
            }

            printf("%d ", value);

            /* 在 j 迴圈內，把這個 C[i][j] 存進 C 的第 i 列 */
            if (value != 0) {
                node *new_node = malloc(sizeof *new_node);
                if (new_node == NULL) {
                    fprintf(stderr, "記憶體配置失敗。\n");
                    free_matrix(&C);
                    return 0;
                }

                new_node->c = j;
                new_node->v = value;
                new_node->n = NULL;

                if (C.rows[i].f == NULL) {
                    C.rows[i].f = new_node;
                } else {
                    C.rows[i].l->n = new_node;
                }
                C.rows[i].l = new_node;
            }
        }
        printf("\n");
    
    }
    printf("2.List format\n");
    int m_size = 0;
    for(int i =1; i<=C.m; i++){
        printf("row: %d \n",i);
        for (node *pc = C.rows[i].f; pc != NULL; pc = pc->n) {
            printf("column: %d, value: %d\n", pc->c, pc->v);    
            m_size++;
        }
    }
    printf("Memory Amount: %d\n", m_size*3); // 每個節點包含三個整數 (c, v, n)大小皆為1
    free_matrix(&C);
    return 1;
}




int main(){
    
    printf("請輸入A, B矩陣列數和行數（例如：3 4）：");
    int m, n;
    if (scanf("%d %d", &m, &n) != 2 || m <= 0 || n <= 0) {
        printf("輸入錯誤，列數和行數必須是正整數。\n");
        return 1;}

    SpaceMatrix A = {0, 0, NULL};
    if (!matrix(m, n, &A)) {
        return EXIT_FAILURE;
    }

    printf("輸入的矩陣：\n");
    print_matrix(&A);


    printf("請輸入B矩陣列數和行數（例如：3 4）：");
    int m2, n2;
    if (scanf("%d %d", &m2, &n2) != 2 || m2 <= 0 || n2 <= 0) {
        printf("輸入錯誤，列數和行數必須是正整數。\n");
        return 1;}

    SpaceMatrix B = {0, 0, NULL};
    if (!matrix(m2, n2, &B)) {
        free_matrix(&A);
        return EXIT_FAILURE;
    }

    printf("輸入的矩陣：\n");
    print_matrix(&B);

    //矩陣加法 (A + B)
    add_matrix(&A, &B);

    // 矩陣乘法 A X B
    multiple_matrix(&A, &B);
    free_matrix(&A);
    free_matrix(&B);


    return EXIT_SUCCESS;
}


