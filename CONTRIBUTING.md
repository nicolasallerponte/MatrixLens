# Contributing to MatrixLens

Thank you for your interest in contributing to MatrixLens! This document provides guidelines and instructions for contributing.

## How to Contribute

### Reporting Bugs

If you find a bug, please open an [issue](https://github.com/nicolasallerponte/MatrixLens/issues) with:

- A clear, descriptive title
- Steps to reproduce the behavior
- Expected behavior vs actual behavior
- Your environment (OS, GCC version, Python version)
- Screenshots or terminal output if applicable

### Suggesting Features

Feature requests are welcome. Please open an [issue](https://github.com/nicolasallerponte/MatrixLens/issues) and describe:

- The problem your feature would solve
- Your proposed solution
- Any alternatives you've considered

### Pull Requests

1. **Fork** the repository
2. **Create a branch** from `main`:
   ```bash
   git checkout -b feature/your-feature-name
   ```
3. **Make your changes** following the guidelines below
4. **Test your changes**:
   ```bash
   make clean && make
   make test
   ```
5. **Commit** with a clear message:
   ```bash
   git commit -m "feat: add support for LFU eviction policy"
   ```
6. **Push** to your fork and submit a **Pull Request**

## Development Setup

```bash
# Clone your fork
git clone https://github.com/YOUR_USERNAME/MatrixLens.git
cd MatrixLens

# Build the C engine
make

# Install Python dependencies
uv sync

# Start the dev server
uv run uvicorn web.api.server:app --port 8000 --reload
```

## Code Guidelines

### C Code (`src/`, `include/`)

- Follow existing code style (K&R braces, 4-space indentation)
- All functions must have a documentation comment explaining purpose and parameters
- Memory management: every `malloc` must have a corresponding `free`
- Test with Valgrind for memory leaks when modifying allocation code:
  ```bash
  valgrind --leak-check=full ./bin/matrix_lens 256 32 32 8
  ```

### Python Code (`web/`)

- Follow PEP 8 conventions
- Use type hints for function signatures
- Keep the API server stateless (caching is the only exception)

### Frontend (`web/ui/`)

- Pure HTML/CSS/JS only — no frameworks or build tools
- Maintain the Zara-inspired design language (monochrome, Inter font, generous whitespace)
- All interactive elements must have unique `id` attributes
- Test responsiveness at mobile (375px) and desktop (1440px) widths

## Commit Message Convention

Use [Conventional Commits](https://www.conventionalcommits.org/):

| Prefix      | Usage                            |
| ----------- | -------------------------------- |
| `feat:`     | New feature                      |
| `fix:`      | Bug fix                          |
| `perf:`     | Performance improvement          |
| `docs:`     | Documentation changes            |
| `style:`    | Code style (formatting, not CSS) |
| `refactor:` | Code refactoring                 |
| `test:`     | Adding or updating tests         |

## Areas for Contribution

Here are some areas where contributions would be especially valuable:

- **New eviction policies** — LFU, FIFO, Random replacement
- **Additional matrix algorithms** — Strassen, transpose-then-multiply
- **Performance optimizations** — SIMD intrinsics, OpenMP parallelism in the C engine
- **Cache visualization** — Visual representation of cache state over time
- **Export functionality** — PDF/CSV report generation from audit results
- **Dark mode** — Zara-compatible dark theme for the dashboard

## Questions?

Feel free to open an issue or reach out. We're happy to help!
