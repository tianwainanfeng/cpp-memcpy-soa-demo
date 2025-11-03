// types.h
#pragma once

#include <cstdint>
#include <cstring>
#include <type_traits>
#include <vector>
#include <cassert>


// Example: a simple memcpy-able type (Array-of-Structure)
struct ParticleAoS {
  float x;
  float y;
  float z;
  float vx;
  float vy;
  float vz;
  uint32_t id;
};

// static assertions to ensure it's safe to memcpy
static_assert(std::is_trivially_copyable_v<ParticleAoS>, "ParticleAoS must be trivially copyable");

// SOA (Structure-of-Array) representation
struct ParticleSOA {
  std::vector<float> x, y, z;
  std::vector<float> vx, vy, vz;
  std::vector<uint32_t> id;

  explicit ParticleSOA(size_t n=0) {
    resize(n);
  }
  void resize(size_t n) {
    x.resize(n); y.resize(n); z.resize(n);
    vx.resize(n); vy.resize(n); vz.resize(n);
    id.resize(n);
  }
  size_t size() const { return x.size(); }
};

// Helper: fill with deterministic values (for test)
inline void fill_aos(std::vector<ParticleAoS>& a) {
  for (size_t i = 0; i < a.size(); ++i) {
    a[i].x = float(i) + 0.1f;
    a[i].y = float(i) + 0.2f;
    a[i].z = float(i) + 0.3f;
    a[i].vx = float(i) + 0.4f;
    a[i].vy = float(i) + 0.5f;
    a[i].vz = float(i) + 0.6f;
    a[i].id = uint32_t(i);
  }
}

inline void fill_soa(ParticleSOA& s) {
  size_t n = s.size();
  for (size_t i = 0; i < n; ++i) {
    s.x[i] = float(i) + 0.1f;
    s.y[i] = float(i) + 0.2f;
    s.z[i] = float(i) + 0.3f;
    s.vx[i] = float(i) + 0.4f;
    s.vy[i] = float(i) + 0.5f;
    s.vz[i] = float(i) + 0.6f;
    s.id[i] = uint32_t(i);
  }
}

