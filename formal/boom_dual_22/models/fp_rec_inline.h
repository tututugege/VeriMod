#pragma once
#include <cstdint>
namespace llmcpp_fp {
static inline uint32_t _fpp_clz32(uint32_t x) {
  uint32_t n = 0;
  if ((x & 0xffff0000u) == 0) { n += 16; x <<= 16; }
  if ((x & 0xff000000u) == 0) { n += 8;  x <<= 8;  }
  if ((x & 0xf0000000u) == 0) { n += 4;  x <<= 4;  }
  if ((x & 0xc0000000u) == 0) { n += 2;  x <<= 2;  }
  if ((x & 0x80000000u) == 0) { n += 1; }
  return n;
}
static inline uint32_t _fpp_clz64(uint64_t x) {
  uint32_t n = 0;
  if ((x & 0xffffffff00000000ull) == 0) { n += 32; x <<= 32; }
  if ((x & 0xffff000000000000ull) == 0) { n += 16; x <<= 16; }
  if ((x & 0xff00000000000000ull) == 0) { n += 8;  x <<= 8;  }
  if ((x & 0xf000000000000000ull) == 0) { n += 4;  x <<= 4;  }
  if ((x & 0xc000000000000000ull) == 0) { n += 2;  x <<= 2;  }
  if ((x & 0x8000000000000000ull) == 0) { n += 1; }
  return n;
}
static inline uint64_t f32_to_rec33_inline(uint32_t ieee) {
  uint64_t sign = (ieee >> 31) & 1u;
  uint32_t expIn = (ieee >> 23) & 0xffu;
  uint32_t fractIn = ieee & 0x7fffffu;
  bool isZeroExp = (expIn == 0), isZeroFract = (fractIn == 0);
  if (isZeroExp && isZeroFract) return sign << 32;
  uint32_t normDist = isZeroExp ? (_fpp_clz32(fractIn) - 9u) : 0u;
  uint32_t subnormFract = ((fractIn << normDist) << 1) & 0x7fffffu;
  uint32_t adjustedExp = ((isZeroExp ? (~normDist & 0x1ffu) : expIn) + (0x80u | (isZeroExp ? 2u : 1u))) & 0x1ffu;
  uint32_t expOut = (expIn == 0xffu) ? (isZeroFract ? 0x180u : 0x1c0u) : adjustedExp;
  uint32_t fractOut = isZeroExp ? subnormFract : fractIn;
  return (sign << 32) | ((uint64_t)(expOut & 0x1ffu) << 23) | fractOut;
}
static inline unsigned __int128 f64_to_rec65_inline(uint64_t ieee) {
  unsigned __int128 sign = (ieee >> 63) & 1ull;
  uint32_t expIn = (uint32_t)((ieee >> 52) & 0x7ffu);
  uint64_t fractIn = ieee & 0xfffffffffffffull;
  bool isZeroExp = (expIn == 0), isZeroFract = (fractIn == 0);
  if (isZeroExp && isZeroFract) return sign << 64;
  uint32_t normDist = isZeroExp ? (_fpp_clz64(fractIn) - 12u) : 0u;
  uint64_t subnormFract = ((fractIn << normDist) << 1) & 0xfffffffffffffull;
  uint32_t adjustedExp = ((isZeroExp ? (~normDist & 0xfffu) : expIn) + (0x400u | (isZeroExp ? 2u : 1u))) & 0xfffu;
  uint32_t expOut = (expIn == 0x7ffu) ? (isZeroFract ? 0xc00u : 0xe00u) : adjustedExp;
  uint64_t fractOut = isZeroExp ? subnormFract : fractIn;
  return (sign << 64) | ((unsigned __int128)(expOut & 0xfffu) << 52) | fractOut;
}
}
