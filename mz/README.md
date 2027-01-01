# mz

A Mozhi package (mz)

## Install

```bash
mz i github:<owner>/mz
```

## Usage

```text
import mz

echo(mz.hello())
```

## Develop

```bash
mz test
mz run examples/demo.mz
```

## Layout

```text
mz/
├── mozhi.toml
├── src/
│   └── main.mz
├── tests/
│   └── basic.test.mz
└── examples/
    └── demo.mz
```

## Release

1. Update version in `mozhi.toml` and `CHANGELOG.md`.
2. Tag the release: `git tag v0.1.0 && git push origin v0.1.0`.
3. Consumers install with `mz i github:<owner>/mz@v0.1.0`.
