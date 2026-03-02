<p align="center">
  <h1 align="center">MATRIX LENS</h1>
  <p align="center">
    <strong>Cache-aware audit tool for matrix multiplication kernels</strong>
  </p>
  <p align="center">
    Visualize how tiling strategies eliminate cache misses in high-performance computing.
  </p>
  <p align="center">
    <a href="https://github.com/nicolasallerponte/MatrixLens/blob/main/LICENSE"><img src="https://img.shields.io/badge/License-GPL--3.0-blue.svg" alt="License: GPL-3.0"></a>
    <img src="https://img.shields.io/badge/C-00599C?style=flat&logo=c&logoColor=white" alt="C">
    <img src="https://img.shields.io/badge/FastAPI-009688?style=flat&logo=fastapi&logoColor=white" alt="FastAPI">
    <img src="https://img.shields.io/badge/Chart.js-FF6384?style=flat&logo=chartdotjs&logoColor=white" alt="Chart.js">
  </p>
</p>

<p align="center">
  <img src="assets/optimizado.gif" alt="MatrixLens Demo" width="700">
</p>

---

## Overview

MatrixLens executes two matrix multiplication algorithms — **naive (i-j-k)** and **tiled (blocked)** — through a custom **set-associative cache simulator** with LRU eviction policy. Every memory access is audited, cache hits and misses are counted, and execution time is measured. Results are rendered in real time on a minimal, Zara-inspired web dashboard.

### The Key Insight

Tiling exploits **temporal locality** by partitioning matrices into sub-blocks that fit entirely within the L1 cache. The difference is dramatic:

|                  | Naive    | Tiled (256KB L1) |
| ---------------- | -------- | ---------------- |
| **Hit Rate**     | ~50%     | ~97%             |
| **Cache Misses** | 134M     | 7.8M             |
| **Speedup**      | baseline | 1.55× faster     |

> With a 256KB L1 and 512×512 matrices, tiled multiplication achieves a **94% reduction** in cache misses.

---

## Architecture

```
┌───────────────┐       ┌────────────────┐       ┌─────────────────┐
│   Dashboard   │──────▶│   FastAPI API   │──────▶│    C Engine      │
│   HTML/JS     │◀──────│   (async)      │◀──────│    (gcc -O3)     │
└───────────────┘       └────────────────┘       └─────────────────┘
  Pure HTML/CSS/JS        Async subprocess         matrix_ops.c
  Chart.js graphs         In-memory cache          cache_sim.c
  Zero frameworks         CORS enabled             main.c (JSON out)
```

### C Engine (`src/`)

The computational core, compiled with `-O3` optimization:

- **`matrix_ops.c`** — Naive triple-loop and tiled (blocked) multiplication kernels. Both instrument every memory access through the cache simulator.
- **`cache_sim.c`** — Fully configurable set-associative cache with LRU eviction. Supports arbitrary cache size, associativity, and line size. Tracks hits, misses, and access recency via logical clock.
- **`main.c`** — CLI entry point. Runs both kernels, collects timing and cache statistics, outputs structured JSON.

### API Server (`web/api/`)

FastAPI backend with:

- **Async subprocess** — Non-blocking execution of the C binary via `asyncio.create_subprocess_exec`
- **In-memory caching** — Repeated queries with identical parameters return instantly
- **CORS middleware** — Frontend served as static files
- **Static file serving** — Dashboard HTML served at root `/`

### Dashboard (`web/ui/`)

Single-page app with zero Python rendering dependencies:

- **Zara-inspired design** — Ultra-thin Inter typography, monochrome palette, generous whitespace
- **6 metric cards** — Latency, misses, total accesses, speedup factor with staggered entry animations
- **Stacked bar chart** — Hits vs misses comparison (Chart.js)
- **Donut chart** — Tiled hit rate visualization with centered percentage
- **Detailed comparison table** — Full breakdown with deltas
- **States** — Animated idle, loading spinner, error handling
- **Responsive** — Sidebar collapses on mobile with backdrop blur

<p align="center">
  <img src="assets/web1.png" alt="MatrixLens — Idle State" width="700">
</p>

<p align="center">
  <em>Idle state — Zara-inspired minimal interface with configuration sidebar</em>
</p>

<p align="center">
  <img src="assets/web2.png" alt="MatrixLens — Audit Results" width="700">
</p>

<p align="center">
  <em>Audit results — Metric cards, bar chart, donut hit rate, and detailed comparison table</em>
</p>

---

## Quick Start

### Prerequisites

- GCC (any recent version)
- Python ≥ 3.11
- [uv](https://docs.astral.sh/uv/) (Python package manager)

### Build & Run

```bash
# Clone
git clone https://github.com/nicolasallerponte/MatrixLens.git
cd MatrixLens

# Build the C engine
make

# Start the server
uv run uvicorn web.api.server:app --port 8000

# Open http://127.0.0.1:8000
```

### Test the engine directly

```bash
# Run a quick benchmark: 512×512 matrix, tile=32, 32KB L1, 8-way
make test

# Custom parameters
./bin/matrix_lens 1024 64 128 16
```

Output is structured JSON:

```json
{
  "matrix_size": 512,
  "tile_size": 32,
  "cache_config": { "size_kb": 32, "associativity": 8 },
  "naive": { "time": 6.180447, "hits": 133895103, "misses": 134802497 },
  "tiled": { "time": 3.996935, "hits": 264851343, "misses": 7778417 }
}
```

---

## Configuration

| Parameter        | Range      | Default | Description                                 |
| ---------------- | ---------- | ------- | ------------------------------------------- |
| Matrix Dimension | 128 – 2048 | 512     | Square matrix size (N×N)                    |
| L1 Capacity      | 8 – 256 KB | 32      | Simulated L1 data cache size                |
| Associativity    | 1 – 16 way | 8       | Cache set associativity (1 = direct mapped) |
| Tile Size        | 8 – 128    | 32      | Block dimension for tiled multiplication    |

---

## Project Structure

```
MatrixLens/
├── src/
│   ├── main.c              # CLI entry point, JSON output
│   ├── matrix_ops.c        # Naive & tiled multiplication kernels
│   └── cache_sim.c         # Set-associative cache simulator (LRU)
├── include/
│   ├── matrix_ops.h        # Matrix type definitions & kernel signatures
│   └── cache_sim.h         # Cache structures & simulation interface
├── web/
│   ├── api/
│   │   └── server.py       # FastAPI backend (async, cached)
│   └── ui/
│       └── index.html      # Dashboard (HTML/CSS/JS + Chart.js)
├── assets/                 # Screenshots and demo GIF
├── bin/                    # Compiled binary (after make)
├── build/                  # Object files (after make)
├── Makefile                # Build system
└── pyproject.toml          # Python dependencies
```

---

## How It Works

### Cache Simulation

The simulator models a **set-associative cache** with configurable geometry:

```
Total Sets = Cache Size / (Line Size × Associativity)
Set Index  = (Address / Line Size) % Total Sets
Tag        = Address / (Line Size × Total Sets)
```

On each memory access:

1. Compute the **set index** and **tag** from the virtual address
2. Search all **ways** in the set for a matching tag → **Hit** (update LRU timestamp)
3. If no match → **Miss** (evict LRU line, load new block)

### Why Tiling Works

**Naive multiplication** accesses `B[k][j]` with stride equal to the row length, causing cache lines to be loaded and evicted before reuse.

**Tiled multiplication** processes sub-blocks that fit in cache, dramatically increasing the reuse of loaded cache lines before eviction.

```
Naive: B accessed column-wise → stride = N × sizeof(double) → thrashing
Tiled: B accessed within tile → stride = tile × sizeof(double) → fits in L1
```

---

## Contributing

Contributions are welcome! Please read the [Contributing Guidelines](CONTRIBUTING.md) and our [Code of Conduct](CODE_OF_CONDUCT.md) before submitting issues or pull requests.

## Security

If you discover a security vulnerability, please follow our [Security Policy](SECURITY.md).

## License

This project is licensed under the **GNU General Public License v3.0** — see the [LICENSE](LICENSE) file for details.

---

<p align="center">
  Made by <a href="https://github.com/nicolasallerponte">Nicolás Aller Ponte</a>
</p>
