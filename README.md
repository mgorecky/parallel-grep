# parallel-grep

[![CI](https://github.com/mgorecky/parallel-grep/actions/workflows/ci.yml/badge.svg)](https://github.com/mgorecky/parallel-grep/actions/workflows/ci.yml)

A small grep-like tool in C++23 that searches for text in files and directories. The goal is to search many files at the same time on a thread pool and compare the speed with GNU grep.

**Work in progress.** The program works and is tested, but it is still single-threaded.

## Usage

```bash
pargrep PATTERN PATH
```

`PATH` can be a file or a directory. Directories are searched with all their subdirectories. For example, in this repository:

```console
$ ./build/release/pargrep cat tests/data
tests/data/animals.txt:2:cat
```

Matches are printed as `file:line:text` and errors go to standard error. The exit code is 0 when something was found, 1 when nothing was found and 2 on errors, like in grep.

The search is case-sensitive and looks for plain text, not regular expressions.

## Library

The program is built on a small library:

| Function | What it does |
|---|---|
| `containsText` | checks if a line contains the given text |
| `searchStream` | returns matching lines with their numbers from any `std::istream` |
| `searchFile` | opens a file and searches it |
| `searchDirectory` | searches a directory with all its subdirectories |

If a file can't be read, `searchDirectory` adds it to the list of errors and keeps going.

```cpp
#include "pargrep/search.hpp"
#include <print>

int main()
{
	const auto result = pargrep::searchDirectory("src", "TODO");

	for (const auto& file : result.files)
		for (const auto& match : file.matches)
			std::println("{}:{}:{}", file.path.string(), match.lineNumber, match.text);
}
```

## Plans

- [x] Searching files and directories
- [x] Command-line program
- [ ] Searching files in parallel on a thread pool
- [ ] Options: ignoring case, regular expressions, filtering by file extension
- [ ] Benchmarks against GNU grep

## Build and test

You need Clang 18, CMake 3.28 and Ninja. On Ubuntu 24.04:

```bash
sudo apt-get install clang cmake ninja-build g++-14
```

```bash
cmake --preset release
cmake --build --preset release
ctest --preset release
```

The program is then in `build/release/pargrep`.

The tests use GoogleTest and also run the whole program. GitHub Actions runs them on every pull request in four presets: `debug`, `release`, `asan` (memory errors and undefined behavior) and `tsan` (data races).
