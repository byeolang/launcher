[![](https://img.shields.io/github/v/release/byeolang/launcher.svg?include_prereleases&label=latest%20release&style=flat-square)](https://github.com/byeolang/byeol/releases)
[![](https://img.shields.io/github/release-date-pre/byeolang/launcher.svg?label=on&style=flat-square)](https://github.com/byeolang/byeol/releases)
[![GitHub Workflow Status](https://img.shields.io/github/actions/workflow/status/byeolang/launcher/ci-main.yml?style=flat-square)](https://github.com/byeolang/byeol/actions)
[![codecov](https://codecov.io/gh/byeolang/launcher/branch/main/graph/badge.svg)](https://codecov.io/gh/byeolang/byeol)
![](https://img.shields.io/github/languages/code-size/byeolang/launcher.svg?style=flat-square)
![GitHub Downloads (all assets, all releases)](https://img.shields.io/github/downloads/byeolang/launcher/total?style=flat-square)
[![Discord](https://img.shields.io/discord/1080131343012339712?style=flat-square)](https://discord.com/channels/1080131343012339712/)

Byeol, <br/>The new programming language.
=======================================

    ! Please be advised that 'byeol' can't support below features now. we're working in progress.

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

To build against local `stela` and `indep` checkouts instead of the pinned ones, point
CMake's FetchContent at them:

    cmake -DFETCHCONTENT_SOURCE_DIR_STELA_DEP=../stela \
          -DFETCHCONTENT_SOURCE_DIR_INDEP_DEP=../indep build

#### Using the launcher

The launcher ships as `byeol`. It keeps `config.stela` and `toolchains/` in its own folder.

    byeol list                  # installed toolchains, and the ones you can get
    byeol install 0.2.13        # a release; 0.2.13-stable for another channel
    byeol use 0.2.13            # makes it the active toolchain
    byeol remove 0.2.12         # deletes one that isn't in use
    byeol --help                # these commands, then the active toolchain's help
    byeol fmt a.by              # a program the active toolchain names gets the rest
    byeol hello.by              # anything else goes to the toolchain's byeol

The first run with nothing installed gets the latest release and uses it. The list comes
from `listUrl` in `config.stela`, by default
`https://raw.githubusercontent.com/byeolang/index/main/toolchains.stela`.

#### Let's make something with byeol!

    Oh,... Ummmm. Not yet.
