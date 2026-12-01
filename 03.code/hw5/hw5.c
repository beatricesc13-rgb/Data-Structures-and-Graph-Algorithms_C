#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define VAR_COUNT 26
#define MAX_LINE 512
#define STACK_SIZE 256

// =========================================================================
// 1. 自行實作的資料結構 (Data Structures) [6]
// =========================================================================

// (1) 26 個小寫字母變數儲存表 ('a' ~ 'z') [3]
typedef struct {
    double values[VAR_COUNT];     // 變數數值 (double 浮點數) [2]
    bool is_defined[VAR_COUNT];   // 變數是否被賦值過 (用來進行未定義錯誤檢查) [5]
} VariableTable;

// (2) 運算子堆疊 (Operator Stack) - 用於 Shunting Yard 演算法 [3]
typedef struct {
    char items[STACK_SIZE];
    int top;
} OpStack;

// (3) 數值堆疊 (Operand Stack) - 用於運算求值
typedef struct {
    double items[STACK_SIZE];
    int top;
} ValStack;

// =========================================================================
// 2. 堆疊操作與變數管理函式
// =========================================================================

void init_variable_table(VariableTable *table) {
    for (int i = 0; i < VAR_COUNT; i++) {
        table->values[i] = 0.0;
        table->is_defined[i] = false;
    }
}

bool set_variable(VariableTable *table, char var_name, double value) {
    if (var_name < 'a' || var_name > 'z') return false;
    int idx = var_name - 'a';
    table->values[idx] = value;
    table->is_defined[idx] = true;
    return true;
}

bool get_variable(const VariableTable *table, char var_name, double *out_value) {
    if (var_name < 'a' || var_name > 'z') return false;
    int idx = var_name - 'a';
    // 若變數尚未經過賦值，印出未定義錯誤訊息 [5]
    if (!table->is_defined[idx]) {
        printf("Error: Variable '%c' is undefined.\n", var_name);
        return false;
    }
    *out_value = table->values[idx];
    return true;
}

// 堆疊操作函式
void init_op_stack(OpStack *s) { s->top = -1; }
bool is_empty_op(OpStack *s) { return s->top == -1; }
void push_op(OpStack *s, char op) { s->items[++(s->top)] = op; }
char pop_op(OpStack *s) { return s->items[(s->top)--]; }
char top_op(OpStack *s) { return s->items[s->top]; }

void init_val_stack(ValStack *s) { s->top = -1; }
void push_val(ValStack *s, double val) { s->items[++(s->top)] = val; }
double pop_val(ValStack *s) { return s->items[(s->top)--]; }

// 判斷運算子優先順序 (* / 高於 + -) [1, 2]
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0; // '(' 的優先度最低
}

// 執行單步四則運算
bool apply_op(char op, ValStack *vals) {
    if (vals->top < 1) return false;
    double b = pop_val(vals);
    double a = pop_val(vals);
    if (op == '/' && b == 0.0) {
        printf("Error: Division by zero.\n");
        return false;
    }
    if (op == '+') push_val(vals, a + b);
    else if (op == '-') push_val(vals, a - b);
    else if (op == '*') push_val(vals, a * b);
    else if (op == '/') push_val(vals, a / b);
    return true;
}

// =========================================================================
// 3. Shunting Yard 運算式解析與求值 [3]
// =========================================================================

bool evaluate_expression(const char *expr, VariableTable *vars, double *out_result) {
    OpStack ops;
    ValStack vals;
    init_op_stack(&ops);
    init_val_stack(&vals);

    int i = 0;
    while (expr[i] != '\0') {
        // 跳過空白字元
        if (isspace(expr[i])) {
            i++;
            continue;
        }

        // 1. 讀取常數數字 (n: double 正數) [2, 4]
        if (isdigit(expr[i]) || expr[i] == '.') {
            char *endptr;
            double num = strtod(&expr[i], &endptr);
            push_val(&vals, num);
            i = (int)(endptr - expr);
        }
        // 2. 讀取變數 (v: 'a' ~ 'z') [3]
        else if (islower(expr[i])) {
            char var_name = expr[i];
            double val;
            if (!get_variable(vars, var_name, &val)) {
                return false; // 未定義變數，在中斷求值 [5]
            }
            push_val(&vals, val);
            i++;
        }
        // 3. 左括號 '(' [2]
        else if (expr[i] == '(') {
            push_op(&ops, '(');
            i++;
        }
        // 4. 右括號 ')' [2]
        else if (expr[i] == ')') {
            while (!is_empty_op(&ops) && top_op(&ops) != '(') {
                char op = pop_op(&ops);
                if (!apply_op(op, &vals)) return false;
            }
            if (is_empty_op(&ops)) {
                printf("Error: Mismatched parentheses.\n");
                return false;
            }
            pop_op(&ops); // 彈出 '('
            i++;
        }
        // 5. 運算子 (+, -, *, /) [2]
        else if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/') {
            char current_op = expr[i];
            while (!is_empty_op(&ops) && precedence(top_op(&ops)) >= precedence(current_op)) {
                char op = pop_op(&ops);
                if (!apply_op(op, &vals)) return false;
            }
            push_op(&ops, current_op);
            i++;
        }
        else {
            printf("Error: Invalid character '%c'.\n", expr[i]);
            return false;
        }
    }

    // 處理 Stack 中剩餘的運算子
    while (!is_empty_op(&ops)) {
        char op = pop_op(&ops);
        if (op == '(') {
            printf("Error: Mismatched parentheses.\n");
            return false;
        }
        if (!apply_op(op, &vals)) return false;
    }

    if (vals.top != 0) {
        printf("Error: Invalid expression evaluation.\n");
        return false;
    }

    *out_result = pop_val(&vals);
    return true;
}

// =========================================================================
// 4. 主程式 (Line-by-Line 輸入解析與求值) [4]
// =========================================================================

int main() {
    VariableTable vars;
    init_variable_table(&vars);

    char line[MAX_LINE];

    // 逐行讀取輸入直到檔案結束 (EOF) [4]
    while (fgets(line, sizeof(line), stdin) != NULL) {
        // 移除行末換行符
        line[strcspn(line, "\r\n")] = '\0';

        // 檢查是否為空行
        int start = 0;
        while (line[start] != '\0' && isspace(line[start])) start++;
        if (line[start] == '\0') continue;

        // 檢查是否為賦值語句 S -> v = E [3]
        char target_var = '\0';
        const char *expr_ptr = line;

        if (islower(line[start])) {
            int p = start + 1;
            while (line[p] != '\0' && isspace(line[p])) p++;
            if (line[p] == '=') {
                target_var = line[start];
                expr_ptr = &line[p + 1]; // 指向 '=' 後方的算術運算式 E [3]
            }
        }

        // 計算算術運算式 E [1, 3]
        double result = 0.0;
        if (evaluate_expression(expr_ptr, &vars, &result)) {
            if (target_var != '\0') {
                // 賦值語句：記錄變數並印出 "v = result" [3, 5]
                set_variable(&vars, target_var, result);
                printf("%c = %g\n", target_var, result);
            } else {
                // 純運算式：直接印出結果數值 [5]
                printf("%g\n", result);
            }
        }
    }

    return 0;
}



