# memcpy_soa_demo

Demo project to illustrate:
- memcpy-able data structures (trivially copyable / standard-layout)
- AoS (Array of Structures) vs SOA (Structure of Arrays)
- Quick microbenchmark comparing memcpy vs element-wise copy

## Build
```bash
mkdir build
cd build
cmake ..
cmake --build . -- -j
./memcpy_soa_demo
./benchmark
