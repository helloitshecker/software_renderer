#pragma once
#include <cstdint>
#include <assert.h>
#include <span>

using u8 	= std::uint8_t;
using u16 	= std::uint16_t;
using u32 	= std::uint32_t;
using u64 	= std::uint64_t;
using i8 	= std::int8_t;
using i16 	= std::int16_t;
using i32 	= std::int32_t;
using i64 	= std::int64_t;
using f32 	= float;
using f64 	= double;
using c8    = char;
using uc8   = unsigned char;

constexpr u8  U8MAX  = UINT8_MAX;
constexpr u16 U16MAX = UINT16_MAX;
constexpr u32 U32MAX = UINT32_MAX;
constexpr u64 U64MAX = UINT64_MAX;
constexpr i8  I8MAX  = INT8_MAX;
constexpr i16 I16MAX = INT16_MAX;
constexpr i32 I32MAX = INT32_MAX;
constexpr i64 I64MAX = INT64_MAX;
constexpr i8  I8MIN  = INT8_MIN;
constexpr i16 I16MIN = INT16_MIN;
constexpr i32 I32MIN = INT32_MIN;
constexpr i64 I64MIN = INT64_MIN;
constexpr u8  U8MIN  = 0;
constexpr u16 U16MIN = 0;
constexpr u32 U32MIN = 0;
constexpr u64 U64MIN = 0;

using BinaryView = std::span<const u8>;

struct Color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    Color toBGRA() const {
        return {b, g, r, a};
    }
};

template <typename T>
struct PointerWithLength {
    T* p;
    u64 len;

    T& operator[](u64 i) {
        assert(i<len);
        return p[i];
    }

    const T& operator[](u64 i) const {
        assert(i<len);
        return p[i];
    }
};
