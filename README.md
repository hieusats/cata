# Cata

Cata contributors are building an independent C++ project for Strata users. Start with a checkout of `hieusats/cata`. Do not copy the Strata checkout, its history, or local prototypes into Cata.

## Archive the bootstrap files

Keep the archive private. Read the [release rules](docs/RELEASE.md) before sharing anything.

Use a clean checkout on Linux with Git, CMake 3.21 or later, and GNU coreutils. Choose a checkout path without a literal backslash (`\`). Run these commands at the repository root with no existing `cata-source.tar`.

```sh
cmake -DEXPORT=ON -P tests/C001.cmake
cmake -E tar tf cata-source.tar
```

The first command prints the commit and creates `cata-source.tar`. Compare the listing with the [approved paths](docs/contracts/C001.md). This archive contains the bootstrap files only, not the full project.

## Get help

For general support, open an issue in `hieusats/cata` with the commit and steps to reproduce. Include only public information. For suspected leaks or vulnerabilities, use the [private reporting process](SECURITY.md).
