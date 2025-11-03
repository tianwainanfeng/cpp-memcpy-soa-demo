// main.cpp
#include "types.h"
#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <cstring> // memcpy

using namespace std;
using clk = chrono::high_resolution_clock;
using ns = chrono::nanoseconds;

template<typename F>
long long timeit(F f, int interactions = 5) {
  long long best = -1;
  for (int i = 0; i < interactions; ++i) {
    auto t0 = clk::now();
    f();
    auto t1 = clk::now();
    auto d = chrono::duration_cast<ns>(t1 - t0).count();
    if (best < 0 || d < best) best = d;
  }
  return best;
}

int main() {
  cout << "Memcpy vs element-wise copy: AoS and SOA demo\n";

  const size_t N = 5'000'000;
  cout << "N = " << N << "\n";

  // ---- AoS: memcpy-able ----
  vector<ParticleAoS> src(N), dst(N);
  fill_aos(src);
  
  // 1. memcpy: copy whole buffer
  auto memcpy_time = timeit([&]() {
      std::memcpy(dst.data(), src.data(), N * sizeof(ParticleAoS));
      });

  // 2. element-wise copy
  auto elem_time = timeit([&]() {
      for (size_t i = 0; i < N; ++i) {
        dst[i] = src[i];
      }
      });
  
  // verify correctness
  bool ok = true;
  for (size_t i = 0; i < 10; ++i) {
    if (std::memcmp(&src[i], &dst[i], sizeof(ParticleAoS)) != 0) {
      ok = false;
      break;
    }
  }

  cout << "AoS memcpy (best ns): " << memcpy_time << "\n";
  cout << "AoS element-wise assignment (best ns): " << elem_time << "\n";
  cout << "AoS verification pass: " << (ok ? "yes" : "NO") << "\n";
  
  // ---- SOA: copy by copying each contiguous array ----
  ParticleSOA srcs(N), dsts(N);
  fill_soa(srcs);

  auto soa_copy_time = timeit( [&]() {
      // copy each vector's raw memory using memcpy when possible
      std::memcpy(dsts.x.data(), srcs.x.data(), N * sizeof(float));
      std::memcpy(dsts.y.data(), srcs.y.data(), N * sizeof(float));
      std::memcpy(dsts.z.data(), srcs.z.data(), N * sizeof(float));
      std::memcpy(dsts.vx.data(), srcs.vx.data(), N * sizeof(float));
      std::memcpy(dsts.vy.data(), srcs.vy.data(), N * sizeof(float));
      std::memcpy(dsts.vz.data(), srcs.vz.data(), N * sizeof(float));
      std::memcpy(dsts.id.data(), srcs.id.data(), N * sizeof(uint32_t));
      });
  
  // verify one value
  bool ok2 = true;
  for (size_t i = 0; i < 10; ++i) {
    if (dsts.x[i] != srcs.x[i] || dsts.id[i] != srcs.id[i]) {
      ok2 = false;
      break;
    }
  }

  cout << "SOA (memcpy each array) best ns: " << soa_copy_time << "\n";
  cout << "SOA verification pass: " << (ok2 ? "yes" : "NO") << "\n";

  // Compare AoS memcpy vs SOA memcpy
  cout << "\nSummary (best of several runs):\n";
  cout << "AoS memcpy: " << memcpy_time << " ns\n";
  cout << "AoS element-wise: " << elem_time << " ns\n";
  cout << "SOA copy: " << soa_copy_time << " ns\n";

  return 0;
}
