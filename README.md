# 🧬 Genetic Algorithm Library (C++20)

A clean, extensible **Genetic Algorithm** framework written in **C++20**, containerised with Docker (Ubuntu 24.04 + Clang 18). Three sample problems are included to demonstrate different strategy combinations.

---

## 📐 Architecture

The library is built around three abstract base classes in `ga_pkg` and three design patterns that keep everything open for extension and closed for modification.

```
ga_pkg/
├── Chromosome   — gene encoding (abstract)
├── Unit         — individual in the population (abstract)
├── Problem      — problem definition + I/O (abstract)
├── GAfacade     — orchestrates the full GA lifecycle
└── strategies/
    ├── selection/   SelectionStrategy  (Tournament, Rank)
    ├── crossover/   CrossoverStrategy  (SinglePoint, TwoPoint, Uniform)
    └── mutation/    MutationStrategy   (RandomReplacement, Inversion)
```

### 🔄 Dependency Direction

```
GAfacade  ──→  Problem  (abstract)
                  ↑
    OneMaxProblem / FactorySchedulingProblem / WebShoppingProblem

Unit  (abstract)               Chromosome  (abstract)
  ↑                                  ↑
OneMaxUnit              ──→  OneMaxChromosome
FactorySchedulingUnit   ──→  FactorySchedulingChromosome
WebShoppingUnit         ──→  WebShoppingChromosome
```

`Problem` and `Chromosome` are pure abstractions — they know nothing about the classes that use them. This mirrors the classic `Unit → Chromosome` pattern one level up.

### 🎨 Design Patterns Used

| Pattern | Where |
|---|---|
| **Strategy** | `SelectionStrategy`, `CrossoverStrategy`, `MutationStrategy` |
| **Facade** | `GAfacade` wraps `Process` and drives the evolution loop |
| **Template Method** | `GAfacade::runAndPrint` calls `describe → run → printResult` |
| **Prototype** | `Unit::withChromosome` creates a new individual with different genes |
| **Factory Method** | `Problem::createPrototype/Selection/Crossover/Mutation` |

---

## 📁 Project Structure

```
.
├── include/
│   ├── ga_pkg/              # core library (Chromosome, Unit, Problem, GAfacade, strategies)
│   ├── onemax/              # OneMax demo problem
│   ├── FactoryScheduling/   # factory scheduling demo problem
│   └── webShopping/         # web shopping recommendation demo problem
├── src/                     # mirrors include/ structure
├── CMakeLists.txt
├── Dockerfile
└── Makefile
```

---

## 🚀 Quick Start

> **No local C++ toolchain needed.** Everything runs inside Docker.

```bash
# 1. Build the Docker image (only once)
make docker-build

# 2. Configure, compile, and run in one shot
make all
```

Or step by step:

```bash
make cmake   # CMake configure (Debug + ASan + UBSan)
make build   # compile
make run     # execute build/ga
```

Other useful targets:

| Command | Description |
|---|---|
| `make format` | Run `clang-format` |
| `make tidy` | Run `clang-tidy` static analysis |
| `make cppcheck` | Run `cppcheck` logic checks |
| `make clean` | Delete `build/` |
| `make clean-all` | Delete `build/` + prune stopped containers |

---

## 🧩 Implementing a New Problem

1. **Create a Chromosome** — extend `Chromosome`, implement `recombine`, `mutateAt`, `invert`.
2. **Create a Unit** — extend `Unit`, implement `fitness`, `withChromosome`, `generateUnits`.
3. **Create a Problem** — extend `Problem`, implement the four factory methods plus `describe` and `printResult`.
4. **Run it** — pass the problem to `GAfacade::runAndPrint`.

```cpp
// Minimal example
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

You can also use the **fluent API** directly without subclassing `Problem`:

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

## 📦 Available Strategies

### 🏆 Selection
| Class | Description |
|---|---|
| `TournamentSelection(k, size)` | Pick `k` candidates at random, keep the best; repeat `size` times |
| `RankSelection(size)` | Assign selection probability by rank, not raw fitness |

### ✂️ Crossover
| Class | Description |
|---|---|
| `SinglePointCrossover` | One random cut point |
| `TwoPointCrossover` | Two random cut points |
| `UniformCrossover` | Each gene independently chosen from either parent |

### 🔀 Mutation
| Class | Description |
|---|---|
| `RandomReplacementMutation(rate)` | Each gene mutated independently with probability `rate` |
| `InversionMutation` | Reverse a random segment of the chromosome |

---

## 🗂️ Sample Problems

### 1️⃣ OneMax (`onemax/`)
> **Strategies:** Tournament Selection + Single-Point Crossover + Random Replacement Mutation

The classic benchmark: find a binary string of all 1s.
Fitness = number of `1` bits in the chromosome.

### 2️⃣ Factory Scheduling (`FactoryScheduling/`)
> **Strategies:** Rank Selection + Two-Point Crossover + Inversion Mutation

Schedule 600 tasks (100×A, 200×B, 300×C) across 2 machines with 2 workers each to **minimise makespan**.

- Task A (1 h) → Machine 0 only
- Task B (2 h) → either machine
- Task C (3 h) → Machine 1 only

The chromosome is a permutation of all 600 tasks. After crossover, a repair step ensures the A/B/C counts (100/200/300) are always preserved.

### 3️⃣ Web Shopping Recommendation (`webShopping/`)
> **Strategies:** Tournament Selection + Uniform Crossover + Random Replacement Mutation

Recommend purchase quantities for 6 products to **maximise a preference-weighted score** within a budget and weight limit.

Fitness = Σ(preference × quantity), or **0** if any constraint is violated.
Mutation cycles each quantity through `0 → 1 → … → maxQty → 0`.

---

## 🛠️ Build Environment

| Item | Detail |
|---|---|
| Base image | `ubuntu:24.04` |
| Compiler | Clang 18 (`clang++`) |
| Standard | C++20 |
| Sanitisers | AddressSanitizer + UndefinedBehaviorSanitizer (enabled by default) |
| Extra tools | `cmake`, `clang-tidy`, `clang-format`, `cppcheck`, `lldb` |
