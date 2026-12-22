#pragma once
#include <cmath>
#include <cstdint>

#include "Decorators.hpp"
#include "half.hpp"

using u8                     = uint8_t;
using u16                    = uint16_t;
using u32                    = uint32_t;
using u64                    = uint64_t;

using i8                     = int8_t;
using i16                    = int16_t;
using i32                    = int32_t;
using i64                    = int64_t;

using boolean                = u8;
using byte                   = u8;
using str_hash               = u64;

using f16                    = half_float::half;
using f32                    = float;
using f64                    = double;

static constexpr f16 F16_MAX = std::numeric_limits<f16>::max();
static constexpr f32 F32_MAX = std::numeric_limits<f32>::max();
static constexpr f64 F64_MAX = std::numeric_limits<f64>::max();

#define CAST(_var, _type) static_cast<_type>(_var)
#define RECAST(_var, _type) reinterpret_cast<_type>(_var)
