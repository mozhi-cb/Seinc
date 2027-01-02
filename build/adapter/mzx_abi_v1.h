/*
 * mzx_abi_v1.h — vendored MZX Library Module ABI, version 1 (minimal).
 *
 * Minimal self-contained copy of the v1 surface of the canonical
 * contract in the Mozhi repository
 * (interpreter/include/mzx_abi.h, MZX_ABI_VERSION == 1) so that the
 * Seinc native adapter builds WITHOUT a Mozhi checkout, keeping the
 * native implementation outside the Mozhi core source tree.
 *
 * The canonical header is authoritative. If Mozhi changes the v1
 * contract (frozen by policy), update this vendored copy and rebuild.
 * v2 (mz_module_init2 / host API / callbacks) is intentionally not
 * vendored: Seinc exports only the v1 scalar surface.
 */
#ifndef SEINC_MZX_ABI_V1_H
#define SEINC_MZX_ABI_V1_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Frozen contract value a v1 module reports in mz_module_desc.abi. */
#define SEINC_MZX_ABI_VERSION 1

/* Value types mirrored from the Mozhi interpreter (v1 surface). */
typedef enum {
    MZ_VALUE_NULL = 0,
    MZ_VALUE_INT,       /* as.i                                        */
    MZ_VALUE_FLOAT,     /* as.f                                        */
    MZ_VALUE_STRING,    /* as.s.ptr (NUL-terminated), as.s.len         */
    MZ_VALUE_BOOL,      /* as.b (0 or 1)                               */
    MZ_VALUE_ARRAY,     /* as.a.items[0..count)                        */
    MZ_VALUE_MAP,       /* as.m.keys/values[0..count), insertion order  */
    MZ_VALUE_ERROR      /* as.e.message                                */
} mz_type;

typedef struct mz_value mz_value;

struct mz_value {
    mz_type type;
    union {
        long long i;
        double f;
        int b;
        struct { const char* ptr; size_t len; } s;
        struct { mz_value** items; size_t count; } a;
        struct { const char** keys; mz_value** values; size_t count; } m;
        struct { const char* message; } e;
    } as;
};

/* One exported function. arity is the minimum required argument count.
 * The runtime passes evaluated arguments as an mz_value array root
 * (type MZ_VALUE_ARRAY). */
typedef struct {
    const char* name;
    int arity;
    mz_value* (*fn)(const mz_value* args, size_t argc);
} mz_export;

typedef struct {
    const char* name;      /* must equal the container metadata name
                            * (the [package] name)                      */
    const char* version;   /* module version string                     */
    int abi;               /* 1 = v1 contract                           */
    size_t export_count;
    const mz_export* exports;
} mz_module_desc;

/* Required module-side symbols (resolved by the loader with dlsym). */
const mz_module_desc* mz_module_init(void);
void mz_value_free(mz_value* v);
/* optional */ void mz_module_shutdown(void);

#ifdef __cplusplus
}
#endif

#endif /* SEINC_MZX_ABI_V1_H */
