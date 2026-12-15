# karpagam-map

A campus navigation and graph visualization tool for Karpagam campus. It models campus locations and paths using a C++ weighted graph and visualizes the layout using Python.

---

## 📌 Project Management

- **Tracker / Board:** https://linear.app/amar-keshav/project/karpagam-map-2d2be4b081e6/overview

---

## 🚀 Prerequisites

- **C++ Compiler**: Clang (`clang++`) or GCC (`g++`) with C++23/C++26 support
- **Python**: `>= 3.11`
- **uv** (recommended Python package runner): [docs.astral.sh/uv](https://docs.astral.sh/uv/)

---

## 🛠️ Setup & Running

### Linux

1. **Install dependencies:**

   ```bash
   # Arch
   sudo pacman -S clang curl python3

   # Install uv
   curl -LsSf https://astral.sh/uv/install.sh | sh
   ```

2. **Build and run:**
   ```bash
   chmod +x run.zsh
   ./run.zsh
   ```

---

### macOS

1. **Install dependencies:**

   ```bash
   # Using Homebrew
   brew install llvm uv python
   ```

2. **Build and run:**
```bash
   chmod +x run.zsh
   ./run.zsh
```
---

### Windows

1. **Install dependencies:**
   - Install **LLVM (Clang)** via [llvm.org releases](https://releases.llvm.org/) or `winget install LLVM.LLVM` (or use MSVC with C++23 support).
   - Install **Python (>= 3.11)** via [python.org](https://www.python.org/) or `winget install Python.Python.3.11`.
   - Install **uv**:
     ```powershell
     powershell -ExecutionPolicy ByPass -c "irm https://astral.sh/uv/install.ps1 | iex"
     ```

2. **Build and run (PowerShell):**
   ```powershell
   # Compile C++ backend
   clang++ -std=c++26 main.cpp -IInclude -o a.exe

   # Run C++ binary
   .\a.exe

   # Render campus map image
   uv run map.py
   ```

```bash
# Debian
sudo apt update && sudo apt install -y clang curl python3

# Install uv
curl -LsSf https://astral.sh/uv/install.sh | sh
```


---

## 🗺️ Output

- Running the C++ binary outputs graph nodes/edges in both an ASCII tree structure and JSON format.
- Running `map.py` parses the graph output and saves a rendered campus layout diagram as `campus_map.png`.
