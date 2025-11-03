#include "../src/types.h"
#include <iostream>
#include <chrono>
#include <cstring>
#include <vector>

using clk = std::chrono::high_resolution_clock;

int main() {
  const size_t N = 5'000'000;
  std::vector<ParticleAoS> src(N), dst(N);
  fill_aos(src);

  // ---- AoS memcpy ----

  auto t0 = clk::now();
  std::memcpy(dst.data(), src.data(), N * sizeof(ParticleAoS));
  auto t1 = clk::now();
  auto dt_aos = std::chrono::duration<double, std::micro>(t1 - t0).count();

  // prevent compiler optimization (use the data)
  double checksum_aos = 0;
  // instead of N, use 10 for example
  for (size_t i = 0; i < 10; ++i) {
    checksum_aos += dst[i].x + dst[i].y + dst[i].z;
  }

  std::cout << "Memcpy " << N << " ParticleAoS in " << dt_aos << " µs\n";
  std::cout << "Checksum AoS: " << checksum_aos << "\n\n";

  // ---- SOA memcpy ----

  ParticleSOA srcs(N), dsts(N);
  fill_soa(srcs);

  t0 = clk::now();
  std::memcpy(dsts.x.data(), srcs.x.data(), N * sizeof(float));
  std::memcpy(dsts.y.data(), srcs.y.data(), N * sizeof(float));
  std::memcpy(dsts.z.data(), srcs.z.data(), N * sizeof(float));
  std::memcpy(dsts.vx.data(), srcs.vx.data(), N * sizeof(float));
  std::memcpy(dsts.vy.data(), srcs.vy.data(), N * sizeof(float));
  std::memcpy(dsts.vz.data(), srcs.vz.data(), N * sizeof(float));
  std::memcpy(dsts.id.data(), srcs.id.data(), N * sizeof(uint32_t));
  t1 = clk::now();
  auto dt_soa = std::chrono::duration<double, std::micro>(t1 - t0).count();

  // Prevent compiler optimization (use the data)
  double checksum_soa = 0.0;
  // instead of N, use 10 for example
  for (size_t i = 0; i < 10; ++i) {
    checksum_soa += dsts.x[i] + dsts.y[i] + dsts.z[i];
  }

  std::cout << "Memcpy SOA (7) arrays in " << dt_soa << " µs\n";
  std::cout << "Checksum SOA: " << checksum_soa << "\n";

  return 0;
}
