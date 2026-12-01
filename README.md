# 資料結構與圖論演算法 Data Structures and Graph Algorithms

本目錄整理「資料結構與圖論演算法」課程的作業題目、實作程式碼與報告。作業編號為 P0 至 P6；目前已完成 P0 至 P5 的程式，P6 題目已提供但尚未加入對應的程式與報告。

## 專案導覽

| 作業 | 主題 | 核心內容 | 程式位置 | 報告 |
|---|---|---|---|---|
| [P0](01.homework/p0.pdf) | 日期格式轉換 | 將 `yyyy/mm/dd` 轉為 `Month dd, yyyy`，並檢查月份和日期的基本範圍 | [hw0](03.code/hw0/hw0.c) | [Assignment 0](02.report/Assignment%200.docx) |
| [P1](01.homework/p1.pdf) | 自訂日期資料型別 | 實作日期驗證、星期計算、日期差，以及增加指定天數 | [hw1](03.code/hw1/hw1.c) | [Assignment 1](02.report/Assignment%201.docx) |
| [P2](01.homework/p2.pdf) | 排序演算法與效能比較 | 實作插入、選擇、快速、合併與堆積排序，並比較不同資料型態的執行時間 | [hw2](03.code/hw2/) | [Assignment 2](02.report/Assignment%202.docx) |
| [P3](01.homework/p3.pdf) | 迷宮最短路徑 | 使用稀疏迷宮輸入與 BFS 找出起點到終點的最短路徑 | [hw3](03.code/hw3/hw3.c) | [Assignment 3](02.report/Assignment%203.docx) |
| [P4](01.homework/p4.pdf) | Sparse Matrix | 使用每列獨立鏈結串列儲存稀疏矩陣，支援規則與串列格式輸出、加法及乘法 | [hw4](03.code/hw4/hw4.c) | [Assignment 4](02.report/Assignment%204.docx) |
| [P5](01.homework/p5.pdf) | 算術運算式與指派敘述求值 | 使用運算子/數值堆疊與 Shunting Yard 演算法解析四則運算式、括號及 26 個小寫變數 | [hw5](03.code/hw5/hw5.c) | [Assignment 5](02.report/Assignment%205.docx) |
| [P6](01.homework/p6.pdf) | Segment Tree | 要求以線性空間建構區間最大值資料結構，並以對數時間處理區間查詢；目前尚未加入程式或報告 | 尚未建立 | 尚未建立 |

## 目錄結構

- `01.homework/`：P0 至 P6 的作業規格 PDF，以及課程大綱。
- `02.report/`：Assignment 0 至 Assignment 5 的 DOCX 報告。
- `03.code/`：作業實作與部分測試程式。

## 各作業說明

### P0：日期格式轉換

P0 是課程的入門作業，從 `yyyy/mm/dd` 讀入日期並輸出英文月份格式。程式會檢查月份與日期是否落在基本範圍內。

主要檔案：

- [hw0.c](03.code/hw0/hw0.c)
- 預先編譯的執行檔：`03.code/hw0/hw0`

範例：

```text
2019/9/20
```

輸出：

```text
September 20, 2019
```

### P1：定義新的日期資料型別

P1 將日期操作封裝成自己的日期邏輯，支援：

- 單一日期轉為英文月份格式並顯示星期。
- 計算兩個日期之間的差距。
- 將日期加上正數天數。
- 對日期格式、年份、月份、閏年及天數範圍進行基本驗證。

主要檔案：

- [hw1.c](03.code/hw1/hw1.c)
- 預先編譯的執行檔：`03.code/hw1/hw1`

程式採取互動式單行輸入，可輸入：

```text
2019/9/20
2018/9/20 - 2019/9/20
2019/9/20 + 365
```

### P2：排序演算法

P2 實作五種排序演算法：

- Insertion Sort
- Selection Sort
- Quick Sort
- Merge Sort
- Heap Sort

目錄中包含 C 與 C++ 實作。C++ 版本使用 `Sort` 類別集中提供演算法；主程式會讀取資料檔並量測各排序演算法的 CPU 時間。排序資料分別儲存在 `sorted_data.txt` 與 `reverse_data.txt`。

主要檔案：

- [hw2.c](03.code/hw2/hw2.c)：C 語言排序實作與時間量測
- [hw2.cpp](03.code/hw2/hw2.cpp)：C++ 主程式
- [Sort.h](03.code/hw2/Sort.h)、[Sort.cpp](03.code/hw2/Sort.cpp)：排序類別與演算法
- [sorted_data.txt](03.code/hw2/sorted_data.txt)
- [reverse_data.txt](03.code/hw2/reverse_data.txt)

執行 C++ 版本時，需由 `03.code/hw2/` 目錄啟動，以確保相對路徑能找到資料檔。

### P3：迷宮最短路徑

P3 使用隊列實作廣度優先搜尋（BFS），在障礙格之外尋找起點 `s` 到終點 `t` 的最短路徑。

程式支援：

- 讀取 `m × n` 維度。
- 使用稀疏格式逐列讀入障礙 `x`、起點 `s` 與終點 `t`。
- 記錄每格的前導節點並回溯完整路徑。
- 同時輸出座標路徑與以步驟編號標示的迷宮矩陣。

主要檔案：

- [hw3.c](03.code/hw3/hw3.c)
- [test.c](03.code/hw3/test.c)：額外測試版本
- 預先編譯的執行檔：`03.code/hw3/hw3`、`03.code/hw3/test`

目前實作以陣列與自訂佇列處理路徑搜尋；若沒有可到達的終點，會輸出找不到路徑的訊息。

### P4：Sparse Matrix

P4 定義 `SpaceMatrix` 資料型別，以每列獨立鏈結串列儲存非零元素，避免建立完整的二維矩陣。

支援功能包括：

- 從維度與「欄位數值對」讀入矩陣。
- 輸出一般矩陣格式。
- 輸出每列的鏈結串列格式與記憶體單位數。
- 執行維度相同的矩陣加法。
- 執行維度相容的矩陣乘法。
- 在維度不相容時印出錯誤訊息。
- 釋放所有動態配置的鏈結串列。

主要檔案：

- [hw4.c](03.code/hw4/hw4.c)
- [test.c](03.code/hw4/test.c)：矩陣建立、加法與乘法測試

### P5：算術運算式與指派敘述求值

P5 使用運算子堆疊與數值堆疊，實作 Dijkstra Shunting Yard 解析流程。

支援功能包括：

- 數字、加減乘除、括號與運算子優先順序。
- 多行讀入，直到 EOF。
- 純運算式求值，例如 `(1 + 2) * (3 - 4) / 5`。
- 小寫字母變數指派，例如 `a = 3.1415926`。
- 使用先前已指派變數，例如 `b = 4 * a + 5`。
- 未定義變數、除以零、括號不匹配與非法字元的錯誤訊息。

主要檔案：

- [hw5.c](03.code/hw5/hw5.c)
- [test.c](03.code/hw5/test.c)：相同功能的測試版本

範例輸入：

```text
1 + 2 * 3
a = 3.1415926
b = 4 * a + 5
```

範例輸出：

```text
7
a = 3.14159
b = 17.5664
```

實際輸出格式取決於程式使用的浮點數格式化設定。

### P6：Segment Tree

P6 要求針對長度為 `n` 的整數序列處理 `m` 個區間最大值查詢：

- 建立線性空間的資料結構。
- 線性時間建構資料結構。
- 每次區間查詢於 `O(log n)` 時間內完成。
- 與逐一掃描區間的暴力方法比較效能與正確性。

題目規格位於 [p6.pdf](01.homework/p6.pdf)。目前目錄尚未建立 `03.code/hw6/` 或 Assignment 6 報告。



## 報告與題目

- 作業規格：`01.homework/p0.pdf` 至 `p6.pdf`
- 課程大綱：`01.homework/outline.pdf`
- 已繳交報告：`02.report/Assignment 0.docx` 至 `Assignment 5.docx`
