/*
 * adapter.h — Seinc native library contract for the MZX ABI adapter.
 *
 * This is the interface a Blood native backend must emit to be loaded
 * by the Mozhi runtime as an MZX library module (see build/adapter/
 * abi.blood for the Blood-language view). adapter.c implements the
 * contract today in C; a Blood-generated library replaces the formula
 * bodies but must keep the descriptor and export table identical.
 *
 * Identity (checked at import by the runtime):
 *   descriptor name    == "Seinc"  (== [package] name == container)
 *   descriptor version == "0.1.0"  (== [package] version)
 *   descriptor abi     == 1        (MZX ABI v1, frozen)
 *   exports            == the 8-entry table below, matching the
 *                         manifest [mzx.exports] section (V07)
 */
#ifndef SEINC_ADAPTER_H
#define SEINC_ADAPTER_H

#include "mzx_abi_v1.h"

#define SEINC_PKG_NAME    "Seinc"
#define SEINC_PKG_VERSION "0.1.0"
#define SEINC_EXPORT_COUNT 8

/* Scalar export surface (arity in parentheses):
 *   momentum(2), kinetic_energy(2), force(2), work(2), power(2),
 *   speed(2), acceleration(3), density(2)
 * All arguments are f64 in Blood terms (MZ_VALUE_FLOAT, with
 * MZ_VALUE_INT accepted and coerced); all results are f64; failures
 * (non-zero divisor required, wrong argument count/type) are reported
 * as MZ_VALUE_ERROR. */
extern const mz_module_desc* seinc_adapter_descriptor(void);

#endif /* SEINC_ADAPTER_H */
