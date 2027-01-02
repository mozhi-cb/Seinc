/*
 * adapter.c — Seinc ABI adapter: real C implementation of the MZX
 * library module ABI, version 1.
 *
 * This is the "Mozhi ABI Adapter" layer of the Seinc pipeline:
 *
 *   Blood source  ->  [Blood compiler]  ->  native library
 *        ->  THIS ADAPTER (export table, type mapping, ownership)
 *        ->  MZX container (`mz pkg build --format mzx`)
 *
 * Until the pre-alpha Blood toolchain ships a native backend, the
 * formula bodies below implement the SAME formulas as the canonical
 * Blood sources in the src/physics module files (the C functions are the
 * adapter's built-in implementations; a Blood-generated library would
 * provide exactly these symbols). The adapter is self-contained:
 * libc + libm only, no global mutable state, no dlopen.
 *
 * Ownership contract (mzx_abi.h):
 *   - Arguments are runtime-owned; never freed, never retained.
 *   - Return values are module-owned (malloc); the runtime deep-copies
 *     them and calls mz_value_free exactly once on the root.
 *   - Errors are MZ_VALUE_ERROR values; the runtime surfaces them as
 *     Mozhi error objects. Failures NEVER report success.
 *
 * Build (inside the package root):
 *   cc -std=c11 -O2 -Wall -Wextra -fPIC -shared \
 *      -o build/Seinc.so build/adapter/adapter.c -lm
 */

#include "adapter.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------------------------------------------------------------- */
/* Module-owned value constructors (malloc; freed by mz_value_free)  */
/* ---------------------------------------------------------------- */

static mz_value* value_float_new(double v) {
    mz_value* out = (mz_value*)malloc(sizeof(mz_value));
    if (!out) return NULL;
    out->type = MZ_VALUE_FLOAT;
    out->as.f = v;
    return out;
}

static mz_value* value_error_new(const char* message) {
    mz_value* out = (mz_value*)malloc(sizeof(mz_value));
    if (!out) return NULL;
    out->type = MZ_VALUE_ERROR;
    out->as.e.message = NULL;
    char* copy = (char*)malloc(strlen(message) + 1);
    if (!copy) {
        free(out);
        return NULL;
    }
    strcpy(copy, message);
    out->as.e.message = copy;
    return out;
}

/* ---------------------------------------------------------------- */
/* mz_value_free — required export. Frees a tree this module built.  */
/* Defensive against every v1 node type so a future export surface   */
/* cannot corrupt the heap (arrays/maps/strings are never produced   */
/* by the current table).                                            */
/* ---------------------------------------------------------------- */

void mz_value_free(mz_value* v) {
    if (!v) return;
    switch (v->type) {
        case MZ_VALUE_ERROR:
            free((void*)v->as.e.message);
            break;
        case MZ_VALUE_STRING:
            free((void*)v->as.s.ptr);
            break;
        case MZ_VALUE_ARRAY:
            for (size_t i = 0; i < v->as.a.count; i++) mz_value_free(v->as.a.items[i]);
            free(v->as.a.items);
            break;
        case MZ_VALUE_MAP:
            for (size_t i = 0; i < v->as.m.count; i++) {
                free((void*)v->as.m.keys[i]);
                mz_value_free(v->as.m.values[i]);
            }
            free(v->as.m.keys);
            free(v->as.m.values);
            break;
        default:
            break; /* NULL / INT / FLOAT / BOOL carry no heap memory */
    }
    free(v);
}

void mz_module_shutdown(void) {
    /* no global state — nothing to release */
}

/* ---------------------------------------------------------------- */
/* Argument extraction: type mapping + validation.                   */
/* Returns 0 on success (*out set). On any failure returns -1 and    */
/* sets *err to a module-owned MZ_VALUE_ERROR describing the problem */
/* (wrong count, wrong type). Never fabricates a numeric result for  */
/* invalid input.                                                    */
/* ---------------------------------------------------------------- */

static int adapter_arg_double(const mz_value* args, size_t argc, size_t index,
                              double* out, mz_value** err) {
    if (args == NULL || args->type != MZ_VALUE_ARRAY) {
        *err = value_error_new("Seinc adapter: internal argument protocol "
                               "violation (expected argument array)");
        return -1;
    }
    if (index >= argc) {
        char buf[96];
        snprintf(buf, sizeof(buf),
                 "Seinc adapter: missing argument %zu of %zu", index + 1, argc);
        *err = value_error_new(buf);
        return -1;
    }
    const mz_value* a = args->as.a.items[index];
    if (a == NULL) {
        *err = value_error_new("Seinc adapter: null argument value");
        return -1;
    }
    switch (a->type) {
        case MZ_VALUE_FLOAT:
            *out = a->as.f;
            return 0;
        case MZ_VALUE_INT:
            /* Mozhi numeric literals arrive as INT; coerce exactly. */
            *out = (double)a->as.i;
            return 0;
        default:
            *err = value_error_new("Seinc adapter: numeric argument "
                                   "expected (f64 surface)");
            return -1;
    }
}

static mz_value* adapter_arg_error(mz_value* err) {
    return err; /* the error value is the module-owned return value */
}

/* ---------------------------------------------------------------- */
/* Formula implementations — the C twins of the Blood sources. */
/* Zero divisors are rejected as errors (the runtime user sees a     */
/* Mozhi error; the Blood sources document the caller-side contract).*/
/* ---------------------------------------------------------------- */

static mz_value* fn_momentum(const mz_value* args, size_t argc) {
    double m, v; mz_value* e = NULL;
    if (adapter_arg_double(args, argc, 0, &m, &e)) return adapter_arg_error(e);
    if (adapter_arg_double(args, argc, 1, &v, &e)) return adapter_arg_error(e);
    return value_float_new(m * v);
}

static mz_value* fn_kinetic_energy(const mz_value* args, size_t argc) {
    double m, v; mz_value* e = NULL;
    if (adapter_arg_double(args, argc, 0, &m, &e)) return adapter_arg_error(e);
    if (adapter_arg_double(args, argc, 1, &v, &e)) return adapter_arg_error(e);
    return value_float_new(0.5 * m * v * v);
}

static mz_value* fn_force(const mz_value* args, size_t argc) {
    double m, a; mz_value* e = NULL;
    if (adapter_arg_double(args, argc, 0, &m, &e)) return adapter_arg_error(e);
    if (adapter_arg_double(args, argc, 1, &a, &e)) return adapter_arg_error(e);
    return value_float_new(m * a);
}

static mz_value* fn_work(const mz_value* args, size_t argc) {
    double f, d; mz_value* e = NULL;
    if (adapter_arg_double(args, argc, 0, &f, &e)) return adapter_arg_error(e);
    if (adapter_arg_double(args, argc, 1, &d, &e)) return adapter_arg_error(e);
    return value_float_new(f * d);
}

static mz_value* fn_power(const mz_value* args, size_t argc) {
    double w, t; mz_value* e = NULL;
    if (adapter_arg_double(args, argc, 0, &w, &e)) return adapter_arg_error(e);
    if (adapter_arg_double(args, argc, 1, &t, &e)) return adapter_arg_error(e);
    if (t == 0.0)
        return value_error_new("power requires a non-zero duration");
    return value_float_new(w / t);
}

static mz_value* fn_speed(const mz_value* args, size_t argc) {
    double d, t; mz_value* e = NULL;
    if (adapter_arg_double(args, argc, 0, &d, &e)) return adapter_arg_error(e);
    if (adapter_arg_double(args, argc, 1, &t, &e)) return adapter_arg_error(e);
    if (t == 0.0)
        return value_error_new("speed requires a non-zero duration");
    return value_float_new(d / t);
}

static mz_value* fn_acceleration(const mz_value* args, size_t argc) {
    double v0, v1, t; mz_value* e = NULL;
    if (adapter_arg_double(args, argc, 0, &v0, &e)) return adapter_arg_error(e);
    if (adapter_arg_double(args, argc, 1, &v1, &e)) return adapter_arg_error(e);
    if (adapter_arg_double(args, argc, 2, &t, &e)) return adapter_arg_error(e);
    if (t == 0.0)
        return value_error_new("acceleration requires a non-zero duration");
    return value_float_new((v1 - v0) / t);
}

static mz_value* fn_density(const mz_value* args, size_t argc) {
    double m, vol; mz_value* e = NULL;
    if (adapter_arg_double(args, argc, 0, &m, &e)) return adapter_arg_error(e);
    if (adapter_arg_double(args, argc, 1, &vol, &e)) return adapter_arg_error(e);
    if (vol == 0.0)
        return value_error_new("density requires a non-zero volume");
    return value_float_new(m / vol);
}

/* ---------------------------------------------------------------- */
/* Descriptor: identity checked at import (PKG012/PKG013 on mismatch)*/
/* ---------------------------------------------------------------- */

static const mz_export SEINC_EXPORTS[SEINC_EXPORT_COUNT] = {
    { "momentum",       2, fn_momentum       },
    { "kinetic_energy", 2, fn_kinetic_energy },
    { "force",          2, fn_force          },
    { "work",           2, fn_work           },
    { "power",          2, fn_power          },
    { "speed",          2, fn_speed          },
    { "acceleration",   3, fn_acceleration   },
    { "density",        2, fn_density        }
};

static const mz_module_desc SEINC_DESC = {
    SEINC_PKG_NAME,
    SEINC_PKG_VERSION,
    SEINC_MZX_ABI_VERSION,
    SEINC_EXPORT_COUNT,
    SEINC_EXPORTS
};

const mz_module_desc* mz_module_init(void) {
    return &SEINC_DESC;
}

const mz_module_desc* seinc_adapter_descriptor(void) {
    return &SEINC_DESC;
}
