# 🧬 遺傳演算法函式庫（C++20）

以 **C++20** 撰寫的簡潔、可擴展**遺傳演算法**框架，透過 Docker（Ubuntu 24.04 + Clang 18）容器化運行環境。內含三個範例問題，示範不同策略組合的使用方式。

---

## 📐 架構

函式庫以 `ga_pkg` 中的三個抽象基底類別為核心，並運用三種設計模式保持「對擴展開放、對修改封閉」的原則。

```
ga_pkg/
├── Chromosome   — 基因編碼（抽象）
├── Unit         — 族群中的個體（抽象）
├── Problem      — 問題定義 + 輸入輸出（抽象）
├── GAfacade     — 協調完整 GA 生命週期
└── strategies/
    ├── selection/   SelectionStrategy  （Tournament、Rank）
    ├── crossover/   CrossoverStrategy  （SinglePoint、TwoPoint、Uniform）
    └── mutation/    MutationStrategy   （RandomReplacement、Inversion）
```

### 🔄 依賴方向

```
GAfacade  ──→  Problem  （抽象）
                  ↑
    OneMaxProblem / FactorySchedulingProblem / WebShoppingProblem

Unit  （抽象）                Chromosome  （抽象）
  ↑                                  ↑
OneMaxUnit              ──→  OneMaxChromosome
FactorySchedulingUnit   ──→  FactorySchedulingChromosome
WebShoppingUnit         ──→  WebShoppingChromosome
```

`Problem` 與 `Chromosome` 皆為純抽象類別，對使用它們的類別一無所知。這正是 `Unit → Chromosome` 模式在上層的體現。

### 🎨 使用的設計模式

| 模式 | 應用位置 |
|---|---|
| **策略（Strategy）** | `SelectionStrategy`、`CrossoverStrategy`、`MutationStrategy` |
| **外觀（Facade）** | `GAfacade` 封裝 `Process` 並驅動演化迴圈 |
| **樣板方法（Template Method）** | `GAfacade::runAndPrint` 依序呼叫 `describe → run → printResult` |
| **原型（Prototype）** | `Unit::withChromosome` 以不同基因建立新個體 |
| **工廠方法（Factory Method）** | `Problem::createPrototype/Selection/Crossover/Mutation` |

---

## 📁 專案結構

```
.
├── include/
│   ├── ga_pkg/              # 核心函式庫（Chromosome、Unit、Problem、GAfacade、strategies）
│   ├── onemax/              # OneMax 範例問題
│   ├── FactoryScheduling/   # 工廠排程範例問題
│   └── webShopping/         # 網路購物推薦範例問題
├── src/                     # 與 include/ 結構對應的原始檔
├── CMakeLists.txt
├── Dockerfile
└── Makefile
```

---

## 🚀 快速開始

> **無需本機安裝任何 C++ 工具鏈。** 所有指令均在 Docker 內執行。

```bash
# 1. 建置 Docker image（僅需一次）
make docker-build

# 2. 一鍵設定、編譯並執行
make all
```

或逐步執行：

```bash
make cmake   # CMake configure（Debug + ASan + UBSan）
make build   # 編譯
make run     # 執行 build/ga
```

其他常用指令：

| 指令 | 說明 |
|---|---|
| `make format` | 執行 `clang-format` |
| `make tidy` | 執行 `clang-tidy` 靜態分析 |
| `make cppcheck` | 執行 `cppcheck` 邏輯檢查 |
| `make clean` | 刪除 `build/` 目錄 |
| `make clean-all` | 刪除 `build/` 並清除停止的容器 |

---

## 🧩 實作新問題

1. **建立 Chromosome** — 繼承 `Chromosome`，實作 `recombine`、`mutateAt`、`invert`。
2. **建立 Unit** — 繼承 `Unit`，實作 `fitness`、`withChromosome`、`generateUnits`。
3. **建立 Problem** — 繼承 `Problem`，實作四個工廠方法以及 `describe` 和 `printResult`。
4. **執行** — 將問題傳入 `GAfacade::runAndPrint`。

```cpp
// 最簡範例
class MyProblem : public Problem {
public:
    std::shared_ptr<Unit>              createPrototype() const override { … }
    std::shared_ptr<SelectionStrategy> createSelection() const override { … }
    std::shared_ptr<CrossoverStrategy> createCrossover() const override { … }
    std::shared_ptr<MutationStrategy>  createMutation()  const override { … }
    void describe()                    const override    { … }
    void printResult(const Unit& best) const override    { … }
};

// main.cpp
GAfacade::runAndPrint(MyProblem{});
```

也可以直接使用**流暢 API**，無需繼承 `Problem`：

```cpp
auto best = GAfacade{}
    .withSelection(std::make_shared<TournamentSelection>(3))
    .withCrossover(std::make_shared<UniformCrossover>())
    .withMutation(std::make_shared<RandomReplacementMutation>(0.05))
    .withPopulationSize(100)
    .withGenerations(200)
    .run(myPrototype);
```

---

## 📦 可用策略

### 🏆 選擇（Selection）
| 類別 | 說明 |
|---|---|
| `TournamentSelection(k, size)` | 隨機挑選 `k` 個候選個體，保留最優者；重複 `size` 次 |
| `RankSelection(size)` | 以排名而非原始適應值決定選擇機率 |

### ✂️ 交叉（Crossover）
| 類別 | 說明 |
|---|---|
| `SinglePointCrossover` | 單一隨機切點 |
| `TwoPointCrossover` | 兩個隨機切點 |
| `UniformCrossover` | 每個基因獨立地從任一親代隨機選取 |

### 🔀 突變（Mutation）
| 類別 | 說明 |
|---|---|
| `RandomReplacementMutation(rate)` | 每個基因以機率 `rate` 獨立突變 |
| `InversionMutation` | 反轉染色體中一段隨機區間 |

---

## 🗂️ 範例問題

### 1️⃣ OneMax（`onemax/`）
> **策略：** Tournament 選擇 + 單點交叉 + 隨機替換突變

經典基準測試：找出全為 1 的二進位字串。
適應值 = 染色體中 `1` 的位元數。

### 2️⃣ 工廠排程（`FactoryScheduling/`）
> **策略：** Rank 選擇 + 兩點交叉 + 反轉突變

將 600 個任務（100×A、200×B、300×C）排程至 2 台各配 2 位工人的機器，**最小化完工時間（makespan）**。

- 任務 A（1 小時）→ 僅限機器 0
- 任務 B（2 小時）→ 任一機器皆可
- 任務 C（3 小時）→ 僅限機器 1

染色體為 600 個任務的排列。交叉後會進行修復步驟，確保 A/B/C 的數量（100/200/300）始終維持正確。

### 3️⃣ 網路購物推薦（`webShopping/`）
> **策略：** Tournament 選擇 + Uniform 交叉 + 隨機替換突變

為 6 項商品推薦購買數量，在預算與重量限制內**最大化偏好加權分數**。

適應值 = Σ（偏好值 × 數量），若違反任一限制則為 **0**。
突變時每個數量循環遞增：`0 → 1 → … → maxQty → 0`。

---

## 🛠️ 建置環境

| 項目 | 細節 |
|---|---|
| 基底映像 | `ubuntu:24.04` |
| 編譯器 | Clang 18（`clang++`） |
| 標準 | C++20 |
| 除錯工具 | AddressSanitizer + UndefinedBehaviorSanitizer（預設開啟） |
| 額外工具 | `cmake`、`clang-tidy`、`clang-format`、`cppcheck`、`lldb` |
