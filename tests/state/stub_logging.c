#include <assert.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define STDMETHODCALLTYPE
#define VKD3D_METHODENTRY(t) static t
#define VKD3D_DBG_CHANNEL VKD3D_DBG_CHANNEL_API

typedef uint32_t UINT;
typedef uint64_t UINT64;
typedef int32_t LONG;
typedef int64_t LONG64;
typedef uint16_t WCHAR;

typedef struct
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t Data4[8];
} GUID;

typedef struct { int8_t X; int8_t Y; } D3D12_SAMPLE_POSITION;
typedef void d3d12_command_list_iface;
typedef void ID3D12ProtectedResourceSession;
typedef void ID3D12CommandQueue;

/* Provide minimal vkd3d_common.h shims so the real
 * include/private/vkd3d_debug.h + vkd3d_atomic.h + config_flags.h are exercised directly. */
#define __VKD3D_COMMON_H
#define ARRAY_SIZE(x) (sizeof(x) / sizeof(*(x)))
#define STATIC_ASSERT(e) extern void __VKD3D_STATIC_ASSERT__(int [(e) ? 1 : -1])
#define VKD3D_PRINTF_FUNC(fmt, args) __attribute__((format(printf, fmt, args)))
#define VKD3D_EXPECT_TRUE(x) __builtin_expect(!!(x), 1)
#define VKD3D_EXPECT_FALSE(x) __builtin_expect(!!(x), 0)

static inline unsigned int vkd3d_popcount(unsigned int v)
{
    return __builtin_popcount(v);
}

#include "vkd3d_debug.h"

static uint32_t g_fixme_calls;
static uint32_t g_trace_calls;
static uint32_t g_total_calls;
static uint32_t g_arg_evals;
static enum vkd3d_dbg_level g_dbg_level = VKD3D_DBG_LEVEL_FIXME;

enum vkd3d_dbg_level vkd3d_dbg_get_level(enum vkd3d_dbg_channel channel)
{
    (void)channel;
    return (enum vkd3d_dbg_level)__atomic_load_n(&g_dbg_level, __ATOMIC_RELAXED);
}

void vkd3d_dbg_printf(enum vkd3d_dbg_channel channel, enum vkd3d_dbg_level level,
        const char *function, const char *fmt, ...)
{
    va_list args;
    char buf[256];

    (void)channel;
    (void)function;

    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    __atomic_add_fetch(&g_total_calls, 1, __ATOMIC_RELAXED);
    if (level == VKD3D_DBG_LEVEL_FIXME)
        __atomic_add_fetch(&g_fixme_calls, 1, __ATOMIC_RELAXED);
    else if (level == VKD3D_DBG_LEVEL_TRACE)
        __atomic_add_fetch(&g_trace_calls, 1, __ATOMIC_RELAXED);
}

static void reset_counts(enum vkd3d_dbg_level level)
{
    __atomic_store_n(&g_dbg_level, level, __ATOMIC_RELAXED);
    __atomic_store_n(&g_fixme_calls, 0, __ATOMIC_RELAXED);
    __atomic_store_n(&g_trace_calls, 0, __ATOMIC_RELAXED);
    __atomic_store_n(&g_total_calls, 0, __ATOMIC_RELAXED);
    __atomic_store_n(&g_arg_evals, 0, __ATOMIC_RELAXED);
}

static __attribute__((unused)) uint32_t count_arg_eval(void)
{
    return __atomic_add_fetch(&g_arg_evals, 1, __ATOMIC_RELAXED);
}

#include "functions.h"

static void emit_once_site_a(void)
{
    FIXME_ONCE("site a eval=%u\n", count_arg_eval());
}

static void emit_once_site_mt(void)
{
    FIXME_ONCE("mt eval=%u\n", count_arg_eval());
}

static void *mt_worker(void *arg)
{
    D3D12_SAMPLE_POSITION pos = { 0, 0 };
    unsigned int i;

    (void)arg;
    for (i = 0; i < 1000; ++i)
    {
        emit_once_site_mt();
        d3d12_command_list_SetSamplePositions((void *)0x1000, 1, 4, &pos);
        d3d12_command_queue_SetMarker((void *)0x2000, 0, NULL, 0);
        d3d12_command_queue_BeginEvent((void *)0x2000, 0, NULL, 0);
        d3d12_command_queue_EndEvent((void *)0x2000);
    }
    return NULL;
}

int main(void)
{
    D3D12_SAMPLE_POSITION pos = { 1, -1 };
    pthread_t threads[4];
    unsigned int i;

    /* 1. Resetting default sample positions (0, 0, NULL) must not log FIXME
     *    and must not consume the one-shot FIXME for non-zero calls. */
    reset_counts(VKD3D_DBG_LEVEL_WARN);
    for (i = 0; i < 100; ++i)
        d3d12_command_list_SetSamplePositions((void *)0x1000, 0, 0, NULL);
    assert(g_fixme_calls == 0);
#ifdef VKD3D_NO_TRACE_MESSAGES
    assert(g_total_calls == 0);
#endif

    /* 2. Clearing protected session (NULL) must not log FIXME or consume FIXME_ONCE. */
    reset_counts(VKD3D_DBG_LEVEL_WARN);
    for (i = 0; i < 100; ++i)
        d3d12_command_list_SetProtectedResourceSession((void *)0x1000, NULL);
    assert(g_fixme_calls == 0);
#ifdef VKD3D_NO_TRACE_MESSAGES
    assert(g_total_calls == 0);
#else
    assert(g_trace_calls == 100);
#endif

    reset_counts(VKD3D_DBG_LEVEL_WARN);
    for (i = 0; i < 100; ++i)
        d3d12_command_list_SetProtectedResourceSession((void *)0x1000, (void *)0x3000);
#ifdef VKD3D_NO_DEBUG_MESSAGES
    assert(g_fixme_calls == 0);
    assert(g_total_calls == 0);
#else
    assert(g_fixme_calls == 1);
    assert(g_total_calls == 1);
#endif

    /* 3. FIXME_ONCE skips argument evaluation and vkd3d_dbg_printf after first hit
     *    whenever TRACE is inactive (and always in release builds). */
    reset_counts(VKD3D_DBG_LEVEL_WARN);
    for (i = 0; i < 50; ++i)
        emit_once_site_a();
#ifdef VKD3D_NO_DEBUG_MESSAGES
    assert(g_fixme_calls == 0);
    assert(g_total_calls == 0);
    assert(g_arg_evals == 0);
#else
    assert(g_fixme_calls == 1);
    assert(g_trace_calls == 0);
    assert(g_total_calls == 1);
    assert(g_arg_evals == 1);
#endif

    /* 4. With VKD3D_DEBUG=trace on a trace-enabled build, subsequent hits emit TRACE. */
    reset_counts(VKD3D_DBG_LEVEL_TRACE);
    for (i = 0; i < 5; ++i)
        emit_once_site_a();
#if defined(VKD3D_NO_TRACE_MESSAGES) || defined(VKD3D_NO_DEBUG_MESSAGES)
    assert(g_trace_calls == 0);
    assert(g_total_calls == 0);
    assert(g_arg_evals == 0);
#else
    assert(g_fixme_calls == 0);
    assert(g_trace_calls == 5);
    assert(g_total_calls == 5);
    assert(g_arg_evals == 5);
#endif

    /* 5. Multi-threaded contention across FIXME_ONCE + stub entry points emits
     *    strictly one FIXME per call site with zero data races. */
    reset_counts(VKD3D_DBG_LEVEL_FIXME);
    for (i = 0; i < 4; ++i)
        assert(pthread_create(&threads[i], NULL, mt_worker, NULL) == 0);
    for (i = 0; i < 4; ++i)
        assert(pthread_join(threads[i], NULL) == 0);

    /* 5 distinct FIXME_ONCE sites hit concurrently:
     * emit_once_site_mt, SetSamplePositions, SetMarker, BeginEvent, EndEvent. */
#ifdef VKD3D_NO_DEBUG_MESSAGES
    assert(g_fixme_calls == 0);
    assert(g_total_calls == 0);
#else
    assert(g_fixme_calls == 5);
    assert(g_trace_calls == 0);
    assert(g_total_calls == 5);
    assert(g_arg_evals == 1);
#endif

    /* One more single-threaded SetSamplePositions(1, 4, &pos) stays silent. */
    reset_counts(VKD3D_DBG_LEVEL_FIXME);
    d3d12_command_list_SetSamplePositions((void *)0x1000, 1, 4, &pos);
    assert(g_fixme_calls == 0);
    assert(g_total_calls == 0);

    return 0;
}
