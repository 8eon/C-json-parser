# High-Performance JSON Parser in C

A blazingly fast JSON parser achieving **3 million parses per second**, demonstrating how low-level optimization can dramatically reduce infrastructure costs at scale.

## Performance Highlights

```
Simple JSON:   2.96M parses/sec  (0.34 μs per parse)
Complex JSON:  731K parses/sec   (1.37 μs per parse)
Nested Arrays: 1.51M parses/sec  (0.66 μs per parse)
```

**10-50x faster than typical interpreted parsers**

## Cost Impact at Scale

Performance optimization translates directly to infrastructure savings:

| Traffic | Standard Parser | C Parser | Annual Savings |
|---------|----------------|----------|----------------|
| 10M requests/day | $4,800/year | $1,200/year | **$3,600 (75%)** |
| 100M requests/day | $48,000/year | $12,000/year | **$36,000 (75%)** |
| 1B requests/day | $480,000/year | $120,000/year | **$360,000 (75%)** |

*Estimates based on AWS t3.medium pricing and request processing capacity*

## Features

- **Complete JSON Support** - Objects, arrays, strings, numbers, booleans, null
- **Recursive Parsing** - Handles deeply nested structures
- **Memory Safe** - Proper allocation and cleanup, no leaks
- **Optimized** - Compiled with `-O3 -march=native`
- **Clean API** - Simple parse, free, and print functions

## Quick Start

### Build

```bash
make
```

### Run Parser

```bash
./json_parser '{"name": "Alice", "age": 30}'
```

### Run Benchmarks

```bash
make bench
```

## Usage

```c
#include "json.h"

// Parse JSON string
JsonValue *value = json_parse("{\"name\": \"Alice\"}");

// Use the parsed data
if (value->type == JSON_OBJECT) {
    // Access object properties
}

// Clean up
json_free(value);
```

## Benchmark Results

Tested on 8-core system with optimization flags:

```
Simple Object: {"name": "Alice", "age": 30}
→ 2,961,769 parses/second

Array: [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
→ 1,511,444 parses/second

Nested: {"users": [{"name": "Alice"}, {"name": "Bob"}]}
→ 989,991 parses/second

Complex: Multiple nested objects and arrays
→ 731,554 parses/second
```

## API Throughput Estimates

Conservative estimates including routing and validation overhead:

- **Single core:** 25,000-50,000 requests/second
- **8-core server:** 200,000-400,000 requests/second
- **Load-balanced cluster:** Millions of requests/second

## Architecture

### Parser Design

```
Input: JSON string
  ↓
Tokenizer (character-by-character)
  ↓
Recursive Descent Parser
  ↓
Output: C data structures
```

### Memory Management

- Stack-based parsing context
- Heap allocation for parsed values
- Recursive cleanup on free
- No memory leaks

### Supported Types

```c
JSON_NULL    → null
JSON_BOOL    → true/false
JSON_NUMBER  → integers and floats
JSON_STRING  → with escape sequences
JSON_ARRAY   → recursive elements
JSON_OBJECT  → key-value pairs
```

## Implementation Details

- **Parser Context:** Tracks position and length
- **Dynamic Arrays:** Auto-growing for arrays and objects
- **Escape Handling:** Full JSON escape sequence support
- **Error Recovery:** Clean failure paths with memory cleanup

## Project Structure

```
├── json.h         - Public API
├── json.c         - Parser implementation
├── main.c         - CLI tool
├── benchmark.c    - Performance testing
├── Makefile       - Build configuration
└── README.md      - This file
```

## Why Performance Matters

This project demonstrates that:

1. **Optimization is economic** - Faster code = lower costs at scale
2. **Low-level matters** - C vs interpreted languages = 10-50x speedup
3. **Real-world impact** - Performance gains translate to business value

## Use Cases

Where high-performance JSON parsing matters:

- **High-traffic APIs** - Handle more requests per server
- **Real-time systems** - Microseconds matter
- **Data pipelines** - Process millions of JSON records
- **Embedded systems** - Limited resources
- **Cost optimization** - Reduce cloud infrastructure spend

## Future Enhancements

Potential optimizations:

- SIMD vectorization for string operations
- Zero-copy string parsing
- Memory pooling for allocations
- Streaming parser for large files
- Node.js native addon integration

## Requirements

- C compiler with C11 support (gcc/clang)
- POSIX system (macOS, Linux)
- Math library (-lm)

## Compilation Flags

```makefile
CFLAGS = -Wall -Wextra -std=c11 -O3 -march=native
```

- `-O3` - Maximum optimization
- `-march=native` - CPU-specific instructions
- `-Wall -Wextra` - All warnings enabled

## Development Philosophy

- **Clean code first** - Readable, maintainable implementation
- **Measure everything** - Benchmarks prove performance claims
- **Real-world focus** - Practical applications, not just theory
- **Cost-aware** - Performance optimization as business value

---

**Proving that performance optimization matters at scale.**
