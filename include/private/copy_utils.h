/*
 * Copyright 2023 Hans-Kristian Arntzen for Valve Corporation
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA
 */

#ifndef __VKD3D_COPY_UTILS_H
#define __VKD3D_COPY_UTILS_H

#ifdef __SSE2__
#include <emmintrin.h>
#elif (defined(__aarch64__) || defined(__arm64ec__) || defined(_M_ARM64) || defined(_M_ARM64EC)) && defined(__ARM_NEON)
#include <arm_neon.h>
#define VKD3D_COPY_UTILS_ARM64_NEON 1
#endif
#include <stdint.h>
#include <memory.h>

#ifdef __SSE2__

#define vkd3d_memcpy_aligned_128_non_temporal(dst, src) do { \
    vkd3d_memcpy_aligned_64_non_temporal((uint8_t *)(dst) + 0, (const uint8_t *)(src) + 0); \
    vkd3d_memcpy_aligned_64_non_temporal((uint8_t *)(dst) + 64, (const uint8_t *)(src) + 64); \
} while(0)

#define vkd3d_memcpy_aligned_64_non_temporal(dst, src) do { \
    __m128i a, b, c, d; \
    a = _mm_load_si128((const __m128i *)(src) + 0); \
    b = _mm_load_si128((const __m128i *)(src) + 1); \
    c = _mm_load_si128((const __m128i *)(src) + 2); \
    d = _mm_load_si128((const __m128i *)(src) + 3); \
    _mm_stream_si128((__m128i *)(dst) + 0, a); \
    _mm_stream_si128((__m128i *)(dst) + 1, b); \
    _mm_stream_si128((__m128i *)(dst) + 2, c); \
    _mm_stream_si128((__m128i *)(dst) + 3, d); \
} while(0)

#define vkd3d_memcpy_aligned_32_non_temporal(dst, src) do { \
    __m128i a, b; \
    a = _mm_load_si128((const __m128i *)(src) + 0); \
    b = _mm_load_si128((const __m128i *)(src) + 1); \
    _mm_stream_si128((__m128i *)(dst) + 0, a); \
    _mm_stream_si128((__m128i *)(dst) + 1, b); \
} while(0)

#define vkd3d_memcpy_aligned_16_non_temporal(dst, src) do { \
    __m128i a; \
    a = _mm_load_si128((const __m128i *)(src)); \
    _mm_stream_si128((__m128i *)(dst), a); \
} while(0)

#define vkd3d_memcpy_aligned_128_cached(dst, src) do { \
    vkd3d_memcpy_aligned_64_cached((uint8_t *)(dst) + 0, (const uint8_t *)(src) + 0); \
    vkd3d_memcpy_aligned_64_cached((uint8_t *)(dst) + 64, (const uint8_t *)(src) + 64); \
} while(0)

#define vkd3d_memcpy_aligned_64_cached(dst, src) do { \
    __m128i a, b, c, d; \
    a = _mm_load_si128((const __m128i *)(src) + 0); \
    b = _mm_load_si128((const __m128i *)(src) + 1); \
    c = _mm_load_si128((const __m128i *)(src) + 2); \
    d = _mm_load_si128((const __m128i *)(src) + 3); \
    _mm_store_si128((__m128i *)(dst) + 0, a); \
    _mm_store_si128((__m128i *)(dst) + 1, b); \
    _mm_store_si128((__m128i *)(dst) + 2, c); \
    _mm_store_si128((__m128i *)(dst) + 3, d); \
} while(0)

#define vkd3d_memcpy_aligned_32_cached(dst, src) do { \
    __m128i a, b; \
    a = _mm_load_si128((const __m128i *)(src) + 0); \
    b = _mm_load_si128((const __m128i *)(src) + 1); \
    _mm_store_si128((__m128i *)(dst) + 0, a); \
    _mm_store_si128((__m128i *)(dst) + 1, b); \
} while(0)

#define vkd3d_memcpy_aligned_16_cached(dst, src) do { \
    __m128i a; \
    a = _mm_load_si128((const __m128i *)(src)); \
    _mm_store_si128((__m128i *)(dst), a); \
} while(0)

static inline void vkd3d_memcpy_aligned_non_temporal(void *dst_, const void *src_, size_t size)
{
    const uint8_t *src = src_;
    uint8_t *dst = dst_;
    size_t i;

    for (i = 0; i + 64 <= size; i += 64)
        vkd3d_memcpy_aligned_64_non_temporal(dst + i, src + i);
    for (; i < size; i += 16)
        vkd3d_memcpy_aligned_16_non_temporal(dst + i, src + i);
}

static inline void vkd3d_memcpy_aligned_cached(void *dst_, const void *src_, size_t size)
{
    const uint8_t *src = src_;
    uint8_t *dst = dst_;
    size_t i;

    for (i = 0; i + 64 <= size; i += 64)
        vkd3d_memcpy_aligned_64_cached(dst + i, src + i);
    for (; i < size; i += 16)
        vkd3d_memcpy_aligned_16_cached(dst + i, src + i);
}

#define vkd3d_memcpy_non_temporal_barrier() _mm_sfence()

#elif defined(VKD3D_COPY_UTILS_ARM64_NEON)

#define vkd3d_memcpy_aligned_64_cached(dst, src) do { \
    uint64x2_t a_, b_, c_, d_; \
    const uint64_t *s_ = (const uint64_t *)(src); \
    uint64_t *d_ptr_ = (uint64_t *)(dst); \
    a_ = vld1q_u64(s_ + 0); \
    b_ = vld1q_u64(s_ + 2); \
    c_ = vld1q_u64(s_ + 4); \
    d_ = vld1q_u64(s_ + 6); \
    vst1q_u64(d_ptr_ + 0, a_); \
    vst1q_u64(d_ptr_ + 2, b_); \
    vst1q_u64(d_ptr_ + 4, c_); \
    vst1q_u64(d_ptr_ + 6, d_); \
} while(0)

#define vkd3d_memcpy_aligned_128_cached(dst, src) do { \
    vkd3d_memcpy_aligned_64_cached((uint8_t *)(dst) + 0, (const uint8_t *)(src) + 0); \
    vkd3d_memcpy_aligned_64_cached((uint8_t *)(dst) + 64, (const uint8_t *)(src) + 64); \
} while(0)

#define vkd3d_memcpy_aligned_32_cached(dst, src) do { \
    uint64x2_t a_, b_; \
    const uint64_t *s_ = (const uint64_t *)(src); \
    uint64_t *d_ptr_ = (uint64_t *)(dst); \
    a_ = vld1q_u64(s_ + 0); \
    b_ = vld1q_u64(s_ + 2); \
    vst1q_u64(d_ptr_ + 0, a_); \
    vst1q_u64(d_ptr_ + 2, b_); \
} while(0)

#define vkd3d_memcpy_aligned_16_cached(dst, src) do { \
    uint64x2_t a_ = vld1q_u64((const uint64_t *)(src)); \
    vst1q_u64((uint64_t *)(dst), a_); \
} while(0)

#if defined(__GNUC__) || defined(__clang__)

#define vkd3d_memcpy_aligned_64_non_temporal(dst, src) do { \
    uint64x2_t a_, b_, c_, d_; \
    const uint64_t *s_ = (const uint64_t *)(src); \
    uint8_t *d_ptr_ = (uint8_t *)(dst); \
    a_ = vld1q_u64(s_ + 0); \
    b_ = vld1q_u64(s_ + 2); \
    c_ = vld1q_u64(s_ + 4); \
    d_ = vld1q_u64(s_ + 6); \
    __asm__ __volatile__( \
        "stnp %q0, %q1, [%4]\n\t" \
        "stnp %q2, %q3, [%4, #32]" \
        : \
        : "w"(a_), "w"(b_), "w"(c_), "w"(d_), "r"(d_ptr_) \
        : "memory"); \
} while(0)

#define vkd3d_memcpy_aligned_128_non_temporal(dst, src) do { \
    vkd3d_memcpy_aligned_64_non_temporal((uint8_t *)(dst) + 0, (const uint8_t *)(src) + 0); \
    vkd3d_memcpy_aligned_64_non_temporal((uint8_t *)(dst) + 64, (const uint8_t *)(src) + 64); \
} while(0)

#define vkd3d_memcpy_aligned_32_non_temporal(dst, src) do { \
    uint64x2_t a_, b_; \
    const uint64_t *s_ = (const uint64_t *)(src); \
    uint8_t *d_ptr_ = (uint8_t *)(dst); \
    a_ = vld1q_u64(s_ + 0); \
    b_ = vld1q_u64(s_ + 2); \
    __asm__ __volatile__( \
        "stnp %q0, %q1, [%2]" \
        : \
        : "w"(a_), "w"(b_), "r"(d_ptr_) \
        : "memory"); \
} while(0)

#define vkd3d_memcpy_aligned_16_non_temporal(dst, src) do { \
    const uint64_t *s_ = (const uint64_t *)(src); \
    uint8_t *d_ptr_ = (uint8_t *)(dst); \
    uint64_t lo_ = s_[0], hi_ = s_[1]; \
    __asm__ __volatile__( \
        "stnp %0, %1, [%2]" \
        : \
        : "r"(lo_), "r"(hi_), "r"(d_ptr_) \
        : "memory"); \
} while(0)

#define vkd3d_memcpy_non_temporal_barrier() __asm__ __volatile__("dmb oshst" ::: "memory")

#else

#define vkd3d_memcpy_aligned_128_non_temporal(dst, src) vkd3d_memcpy_aligned_128_cached(dst, src)
#define vkd3d_memcpy_aligned_64_non_temporal(dst, src) vkd3d_memcpy_aligned_64_cached(dst, src)
#define vkd3d_memcpy_aligned_32_non_temporal(dst, src) vkd3d_memcpy_aligned_32_cached(dst, src)
#define vkd3d_memcpy_aligned_16_non_temporal(dst, src) vkd3d_memcpy_aligned_16_cached(dst, src)
#define vkd3d_memcpy_non_temporal_barrier() ((void)0)

#endif

static inline void vkd3d_memcpy_aligned_non_temporal(void *dst_, const void *src_, size_t size)
{
    const uint8_t *src = src_;
    uint8_t *dst = dst_;
    size_t i;

    for (i = 0; i + 64 <= size; i += 64)
        vkd3d_memcpy_aligned_64_non_temporal(dst + i, src + i);
    for (; i < size; i += 16)
        vkd3d_memcpy_aligned_16_non_temporal(dst + i, src + i);
}

static inline void vkd3d_memcpy_aligned_cached(void *dst_, const void *src_, size_t size)
{
    const uint8_t *src = src_;
    uint8_t *dst = dst_;
    size_t i;

    for (i = 0; i + 64 <= size; i += 64)
        vkd3d_memcpy_aligned_64_cached(dst + i, src + i);
    for (; i < size; i += 16)
        vkd3d_memcpy_aligned_16_cached(dst + i, src + i);
}

#else
#define vkd3d_memcpy_aligned_128_non_temporal(dst, src) memcpy((uint8_t *)(dst), (const uint8_t *)(src), 128)
#define vkd3d_memcpy_aligned_64_non_temporal(dst, src) memcpy((uint8_t *)(dst), (const uint8_t *)(src), 64)
#define vkd3d_memcpy_aligned_32_non_temporal(dst, src) memcpy((uint8_t *)(dst), (const uint8_t *)(src), 32)
#define vkd3d_memcpy_aligned_16_non_temporal(dst, src) memcpy((uint8_t *)(dst), (const uint8_t *)(src), 16)
#define vkd3d_memcpy_aligned_non_temporal(dst, src, size) memcpy((uint8_t *)(dst), (const uint8_t *)(src), size)
#define vkd3d_memcpy_aligned_128_cached(dst, src) memcpy((uint8_t *)(dst), (const uint8_t *)(src), 128)
#define vkd3d_memcpy_aligned_64_cached(dst, src) memcpy((uint8_t *)(dst), (const uint8_t *)(src), 64)
#define vkd3d_memcpy_aligned_32_cached(dst, src) memcpy((uint8_t *)(dst), (const uint8_t *)(src), 32)
#define vkd3d_memcpy_aligned_16_cached(dst, src) memcpy((uint8_t *)(dst), (const uint8_t *)(src), 16)
#define vkd3d_memcpy_aligned_cached(dst, src, size) memcpy((uint8_t *)(dst), (const uint8_t *)(src), size)
#define vkd3d_memcpy_non_temporal_barrier() ((void)0)
#endif

#endif
