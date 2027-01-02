# Contributing to Seinc

## Ground rules

1. **Inspect first.** The Blood sources in `src/` are canonical; the
   Mozhi layer in `mozhi/` is a parity port. Formula changes must
   land in both, with tests.
2. **Preserve compatibility.** The eight recovered core formulas and
   their signatures are frozen API. New functions are additive.
3. **No fake results.** Tests that did not run are not reported as
   passed. Skipped toolchains are reported as skipped. Every claimed
   number comes from an executed command.
4. **No changes to the Mozhi core.** The Mozhi repository is consumed
   at its stable v3.20.0 tag; integration happens through existing
   manifest fields, the single-command build, MZX and the publish
   pipeline. If something is genuinely impossible through those
   surfaces, document the gap first.
5. **No secrets in sources or logs.** Tokens go through the standard
   environment chain (`MOZHI_GH_TOKEN`/`GITHUB_TOKEN`/`GH_TOKEN`)
   and are never echoed.

## Development flow

```sh
scripts/test.sh      # blood suite (or SKIP) + mz test
scripts/build.sh     # source validation + MZX container
scripts/verify.sh    # full V01..V16 pipeline
```

Run `mz test` from the package root (import paths resolve from there).

## Physics correctness

Every formula gets a test with a hand-computable expected value.
Use same-tree expressions for float equality (identical computation
is bit-exact) or `approx_eq` with a defensible tolerance. Remember
the Mozhi quirks: no scientific-notation literals, `/` truncates on
int operands, `assert_eq` compares arrays by reference.

## Branches

Work happens on feature branches (`feat/**`); `main` tracks the
release line. Version bumps update `mozhi.toml`, `CHANGELOG.md` and
the `[release.platforms]` artifact names together.
