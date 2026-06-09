# Emperor Penguins Colony (EPC) Algorithm: HW/SW Co-Design

This project implements the **Emperor Penguins Colony (EPC)** metaheuristic—a bio-inspired swarm optimization algorithm—using a **SystemC Hardware/Software Co-Design** approach. The implementation maximizes throughput by offloading compute-intensive math to a 4-stage pipelined hardware accelerator, while the CPU handles high-level parameter adaptation and population management.

---

## ✨ Architecture & Pipeline
The design employs a **4-stage pipelined hardware accelerator** using `valid`/`ready` handshaking for efficient data streaming between stages.

| Stage | Unit | Responsibility |
| :--- | :--- | :--- |
| 1 | **Distance** | Computes Euclidean distance: $D = \sqrt{\sum(x_{best,i} - x_{cur,i})^2}$. |
| 2 | **Heat** | Calculates thermal attenuation: $Q = e^{-\mu \times D}$. |
| 3 | **Update** | Executes spiral movement and mutation using 4 parallel units. |
| 4 | **Fitness** | Evaluates objective functions (Sphere or Rosenbrock). |

---

## 🛠 Key Features & Optimizations

### ⚡ Parallel Acceleration (Stage 3)
The core spiral movement logic is offloaded to an `Update_Wrapper` containing **4 concurrent Update Units**. 
* **Dimensional Chunking:** For an $N$-dimensional problem, the pipeline slices dimensions into 4 parallel chunks. 
* **Concurrent Update:** Each unit calculates spiral trajectories independently, reducing total execution time by approximately 3.5x–4x compared to serial processing.

### 📈 Convergence & Parameter Tuning
* **Dynamic Decay Models:**
    * 📉 **Exponential Decay:** Applied to $\mu$ and mutation factors for the Sphere function to enable a fast transition from wide-range exploration to fine-tuned exploitation.
    * 📈 **Linear Decay:** Applied for the Rosenbrock function to navigate its complex, deceptive "valleys" by maintaining exploration for longer durations.
* **Algorithmic Robustness:**
    * 🎲 **Dimension Shuffling:** Prevents dimensional bias by randomizing the processing order of axes at the start of every iteration.
    * 🎯 **Stagnation Detection:** Monitors cost variance between iterations; the CPU halts execution early if variance drops below $1e^{-7}$, saving significant simulation cycles.

### 🧮 Fitness Formulas
* **Sphere Function:** $f(x) = \sum_{i=1}^{n} x_i^2$ (Global minimum at $f(0)=0$).
* **Rosenbrock Function:** $f(x) = \sum_{i=1}^{n-1} [100(x_{i+1} - x_i^2)^2 + (x_i - 1)^2]$ (A classic non-convex test problem).

---

## 📁 Project Structure
* **System Control:** `Top.h`, `CPU.cpp`/`h` (State management and streaming).
* **Hardware Modules:** `Distance_Unit.cpp`, `Heat_Unit.cpp`, `Update_Wrapper.cpp`, `Fitness_Unit.cpp`.
* **Utilities:** `Penguin.cpp` (data structures) and `definitions.h` (system constants).

---

## 🚀 Getting Started

### Prerequisites
* **Compiler:** GCC or Clang (supporting C++17)
* **Library:** SystemC 2.3.3+

### Build & Run
1. Ensure the SYSTEMC_HOME environment variable is set to your SystemC installation path in the Makefile.

2. Compile the source files linking against the SystemC library:

   ```bash
   g++ -I$SYSTEMC_HOME/include -L$SYSTEMC_HOME/lib-linux64 -o epc_hw_sw main.cpp *.cpp -lsystemc -lm
   ```

3. Execute:

    ```bash
    ./epc_hw_sw
    ```


