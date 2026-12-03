[![](https://img.shields.io/github/v/release/byeolang/launcher.svg?include_prereleases&label=latest%20release&style=flat-square)](https://github.com/byeolang/byeol/releases)
[![](https://img.shields.io/github/release-date-pre/byeolang/launcher.svg?label=on&style=flat-square)](https://github.com/byeolang/byeol/releases)
[![GitHub Workflow Status](https://img.shields.io/github/actions/workflow/status/byeolang/launcher/ci-main.yml?style=flat-square)](https://github.com/byeolang/byeol/actions)
[![codecov](https://codecov.io/gh/byeolang/launcher/branch/main/graph/badge.svg)](https://codecov.io/gh/byeolang/byeol)
![](https://img.shields.io/github/languages/code-size/byeolang/launcher.svg?style=flat-square)
![GitHub Downloads (all assets, all releases)](https://img.shields.io/github/downloads/byeolang/launcher/total?style=flat-square)
[![Discord](https://img.shields.io/discord/1080131343012339712?style=flat-square)](https://discord.com/channels/1080131343012339712/)

Byeol, <br/>The new programming language.
=======================================

## Purpose
This repository contains shared build conventions and helper modules:
- common options
- warnings policy
- changelog version parsing helper
- release packaging helper
- shared CI workflow

### What's this?
byeol is a interpreter and visual IDE for new programming language, byeol language.
it has following main features.

> * anchor-way development: You can get "so immediately" feedbacks whenever you codes.
        there is no any a "compile" thing. if you're writing down your codes, means that
        you're in debugging at the same time.
>
>
> * Touch the instances: Basically, in order to make your function or class with 'byeol',
        you should write somethings as a text. like other launguages.
        But, because of lack of compling, you always are in a middle of runtime envrionment
        whenever you codes your software. You can see which interactions are made of between
        classes and functions in visualized 3d graphics.
        Visualization can get strong points that make you focus the whole picture of your
        software.
>
> * ModuleStore: Module is simply plug-in. mostly based on c++. you download pods
        which you want anytime.
>
> * Easy to use: we hope who aren't a programmer could join us to make a program with
        byeol. its IDE will be served as a classic GAME.
        pixel art, particle effects, retro sound fx, RPGistic UI, Worldmap, quest and archivement.


### Dev. Environment
> * build: cmake&make, clang, python(for some scripts) + bison + OpenSSL 1.1.0+
> * issue-tracker: github project
> * unit-test: gtest
> * road-map: refer http://free-timeline.com/?shared=10593
> * os: linux, macos, windows + WSL(ubuntu)


### How to Start
#### Let's Build

Preparing: to build 'byeol', following softwares will be needed.

    python 3.+, cmake, make, clang, and OpenSSL 1.1.0+ (libssl-dev on Debian/Ubuntu,
    openssl-devel on RHEL/Fedora, `brew install openssl@3` on macOS)

if you're trying on windows, then it's recommended to use WSL and above softwares.

Then, just enter:

    python ./build/builder.py dbg

All script you need for doing something on 'byeol' is just at builder.py.

For more information, try "builder.py help"

#### Let's make something with byeol!

If the dependency check fails, `by_check_dependency()` stops the current CMake
run with `message(FATAL_ERROR ...)`.

Example with a custom version flag:

```cmake
by_check_dependency(
    NAMES msbuild.exe
    MIN_VERSION 17.0
    VERSION_ARGS /version
)
```

### by_package
This defines the release package of the top-level project and configures CPack to
zip it as `<NAME>-<os>-<arch>[-portable].zip`. It does nothing when the project is
built as a dependency of another repository.

```cmake
by_package(
    TARGETS indep
    HEADER_DIRS ${BY_MODULE_DIR}
)
```

After building, create the package from the build directory:

```bash
cpack --config <build dir>/CPackConfig.cmake -C Release   # -> <build dir>/package/*.zip
```

The package contains:
- the binaries of `TARGETS`: executables, shared libraries and import libraries (`.lib`),
  side by side at the package root.
- every `*.hpp`, `*.h` and `*.inl` under `HEADER_DIRS`, in `include/`.
- `CHANGELOGS.md`, `README.md` and `LICENSE` or `LICENSE.md` from the repository root.

Supported arguments:
- `TARGETS`: targets to ship. List dependency targets too (for example `indep` in
  stela), so that the package works on its own.
- `NAME`: package base name. Default: `PROJECT_NAME`.
- `HEADER_DIRS`: header roots. The root itself is not part of the path:
  `module/indep/def.hpp` in `HEADER_DIRS module` becomes `include/indep/def.hpp`.
- `HEADER_EXCLUDES`: directory names skipped in `HEADER_DIRS`. Default: `test`.
- `DIRECTORIES`, `FILES`: extra directories and files copied to the package root.
- `DOCS`: documents copied to the package root, replacing the default ones.
- `PORTABLE`: appends `-portable` to the name. Use it for standalone builds.

`<os>` is `linux`, `macos` or `win`, and `<arch>` is `x64` or `arm64`. WebAssembly
builds are named `<NAME>-wasm`. Installers such as `.deb` are not made here; they
use `ubuntu` instead of `linux` in their names.

## Shared CI workflow
`.github/workflows/build.yml` is a reusable workflow. It runs only when another
repository calls it, so build-common itself has no CI. It checks formatting, then
builds and tests on Linux, macOS and Windows. With `package: true`, it also runs
CPack and uploads each package as an artifact named after the zip file.

```yaml
jobs:
  ci:
    uses: byeolang/build-common/.github/workflows/build.yml@v0.1.12
    with:
      flex-bison: true
      package: true
```

Inputs:
- `format`: run `build/builder.py format docker` and fail on any diff. Default: `true`.
- `flex-bison`: install Flex and Bison 3.8.2 before building. Default: `false`.
- `test-command`: test command for Linux and macOS. Empty skips tests.
  Default: `python3 build/builder.py test`.
- `package`: build and upload the release package. Default: `false`. Turn it on in
  `ci-release` and `ci-stable` only.
