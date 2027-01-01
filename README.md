# parallel-grep

[![CI](https://github.com/mgorecky/parallel-grep/actions/workflows/ci.yml/badge.svg)](https://github.com/mgorecky/parallel-grep/actions/workflows/ci.yml)

A small grep-like tool in C++23 that searches for text in files and directories. It searches many files at the same time on a thread pool.

**Work in progress.** The program works and is tested. Next I want to speed up searching many small files.

## Usage

```bash
pargrep [-j N] PATTERN PATH
```

`PATH` can be a file or a directory. Directories are searched with all their subdirectories.

`-j N` sets the number of threads, from 1 to 256. By default the program uses as many threads as the CPU has.

For example, in this repository:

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
| `searchDirectory` | searches a directory with all its subdirectories on a given number of threads |

Each file in `searchDirectory` is a separate task for the thread pool. The order of the results doesn't depend on the number of threads. If a file can't be read, `searchDirectory` adds it to the list of errors and keeps going.

```cpp
#include "pargrep/search.hpp"
#include <print>

int main()
{
	const auto result = pargrep::searchDirectory("src", "TODO", 4);

	for (const auto& file : result.files)
		for (const auto& match : file.matches)
			std::println("{}:{}:{}", file.path.string(), match.lineNumber, match.text);
}
```

## Benchmarks

Mean time in milliseconds for different numbers of threads, on an i9-12900K in WSL2:

| Data | 1 | 2 | 4 | 8 | 16 | GNU grep |
|---|---|---|---|---|---|---|
| 20,000 small files | 175 | 56 | 103 | 350 | 370 | 61 |
| 2,000 medium files | 131 | 67 | 35 | 20 | 39 | 130 |
| 1 big file | 96 | 97 | 99 | 98 | 99 | 122 |

With many small files, more threads make the program slower. I'm going to fix that next. One big file is a single task, so threads don't help there.

To run the benchmark, build the `release` preset, install `hyperfine` and run `bash benchmark/run.sh`.

## Plans

- [x] Searching files and directories
- [x] Command-line program
- [x] Searching files in parallel on a thread pool
- [ ] Options: ignoring case, regular expressions, filtering by file extension
- [x] Benchmarks against GNU grep
- [ ] Faster search in many small files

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

The tests use GoogleTest and also run the whole program. GitHub Actions runs them on every pull request:

| System | Compiler | Presets |
|---|---|---|
| Linux | Clang | `debug`, `release`, `asan` (memory errors and undefined behavior), `tsan` (data races) |
| Windows | Clang | `debug`, `release` |
| macOS | GCC | `debug`, `release` |
