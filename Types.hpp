#pragma once
#include <cstdint>
#include <assert.h>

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
