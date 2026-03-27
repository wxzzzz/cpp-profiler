# Performance Profiler

A lightweight C++ performance profiling library.

## Features

- ⏱️ High-precision timing
- 📊 Function call statistics
- 💾 Memory usage tracking
- 📝 Easy-to-use macros

## Usage

```cpp
#include "profiler.h"

int main() {
    PROFILE_FUNCTION();
    
    {
        PROFILE_SCOPE("Heavy computation");
        // your code here
    }
    
    Profiler::PrintResults();
    return 0;
}
```

## Build

```bash
mkdir build && cd build
cmake ..
make
./example
```

## Requirements

- C++17 or later
- CMake 3.10+

## License

MIT
