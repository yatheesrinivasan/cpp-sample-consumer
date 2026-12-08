# cpp-sample-consumer

> 📋 Reviewers: the submission summary and CI evidence are in [factory-ci/docs/submission](https://github.com/yatheesrinivasan/factory-ci/blob/main/docs/submission/README.md).

A **second consumer** of the reusable Golden Path pipeline. It shows that one CI building block serves a different project with a different build configuration, **without copying pipeline logic**.

| | Template (`cpp-golden-path-template`) | This repo |
|---|---|---|
| Component | C11 static library | C++17 library + CLI executable `crc-tool` |
| Presets / matrix | `ci-gcc-debug`, `ci-clang-release` | `gcc-release`, `clang-debug` |
| Where it builds | Toolchain container image (same as DevContainer) | Directly on the GitHub-hosted runner (`toolchainImage: ""`) |
| Test framework | GoogleTest | Plain executable + CTest (`add_test`) and a CLI smoke test |
| Static analysis | `src`, C11 | `src app`, C++17 |
| Artifacts | `libringbuf.a`, `compile_commands.json` | `crc-tool` binary |
| Hooks | none | `post_build`: binary size (text/data/bss) to the job summary |
| Version pin | `@v1` (moving major) | `@v1.0.1` + `factory_ref: v1.0.1` (exact), upgraded by Renovate |

Everything project-specific is in [factory.yaml](factory.yaml) and the 25-line [ci.yml](.github/workflows/ci.yml).

## Build and test locally

```bash
cmake --workflow --preset dev
./build/dev/crc-tool 123456789     # crc16=0x29B1 crc32=0xCBF43926
```

Without a native toolchain:

```bash
docker run --rm -v "$PWD:/src" -w /src ghcr.io/yatheesrinivasan/factory-toolchain:1.0.0 cmake --workflow --preset dev
```

## CI

The CI runs on pull requests and pushes to `main`. See the run's **Summary** for test tables, binary size and traceability, and **Artifacts** for `crc-tool-<preset>`.
