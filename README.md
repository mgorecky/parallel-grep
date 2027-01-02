# parallel-grep

[![CI](https://github.com/mgorecky/parallel-grep/actions/workflows/ci.yml/badge.svg)](https://github.com/mgorecky/parallel-grep/actions/workflows/ci.yml)

A small grep-like tool in C++23 that searches for text in files and directories. It searches many files at the same time on a thread pool.

**Work in progress.** The program works and is tested. Next I want to add more options.

## Usage

```bash
pargrep [OPTIONS] PATTERN PATH
```

`PATH` can be a file or a directory. Directories are searched with all their subdirectories. `--ext` works only for directories, and a file given as `PATH` is always searched.

| Option | What it does |
|---|---|
| `-j N`, `--threads N` | sets the number of threads, from 1 to 256; by default as many as the CPU has |
| `-i`, `--ignore-case` | ignores the difference between upper and lower case |
| `--ext EXT` | searches only files with the given extension; for more than one, use `--ext cpp,hpp` |
| `--regex` | treats `PATTERN` as a regular expression |
| `-h`, `--help` | prints the help message |

Options can go before or after the pattern and path. If the pattern starts with `-`, put `--` before it: `pargrep -- -x src`.

For example, in this repository:

```console
$ ./build/release/pargrep cat tests/data
tests/data/animals.txt:2:cat
```

Matches are printed as `file:line:text` and errors go to standard error. The exit code is 0 when something was found, 1 when nothing was found and 2 on errors, like in grep.

By default the program looks for plain text. The search is case-sensitive unless you use `-i`, which works only for ASCII letters, so `ż` and `Ż` are still different.

With `--regex` you can search for more than one word or match the start and end of a line. Put the expression in quotes, so the shell doesn't change it:

```bash
pargrep --regex "TODO|FIXME" src
```

Regular expressions use `std::regex`, which is much slower than searching for plain text. Some expressions can also crash the program on very long lines (tens of thousands of characters).

## Library

The program is built on a small library:

| Name | What it does |
|---|---|
| `Matcher` | holds the pattern and checks if a line matches it |
| `searchStream` | returns matching lines with their numbers from any `std::istream` |
| `searchFile` | opens a file and searches it |
| `searchDirectory` | searches a directory with all its subdirectories on a given number of threads |

`searchDirectory` splits the files into batches of 64, and each batch is a separate task for the thread pool. The order of the results doesn't depend on the number of threads. If a file can't be read, `searchDirectory` adds it to the list of errors and keeps going.

```cpp
#include "pargrep/search.hpp"
#include <print>

int main()
{
	const pargrep::Matcher matcher("TODO");
	const auto result = pargrep::searchDirectory("src", matcher, 4);

	for (const auto& file : result.files)
		for (const auto& match : file.matches)
			std::println("{}:{}:{}", file.path.string(), match.lineNumber, match.text);
}
```

## Benchmarks

Mean time in milliseconds for different numbers of threads, on an i9-12900K in WSL2:

| Data | 1 | 2 | 4 | 8 | 16 | GNU grep |
|---|---|---|---|---|---|---|
| 20,000 small files | 61 | 34 | 20 | 20 | 21 | 57 |
| 2,000 medium files | 108 | 60 | 33 | 21 | 15 | 130 |
| 1 big file | 93 | 97 | 95 | 102 | 97 | 120 |

At first every file was a separate task. With many small files the threads spent most of their time on the task queue, and 16 threads needed 370 ms, more than a single thread. Now one task is a batch of 64 files and the same search takes 21 ms.

One big file is still a single task, so threads don't help there.

To run the benchmark, build the `release` preset, install `hyperfine` and run `bash benchmark/run.sh`.

## Plans

- [x] Searching files and directories
- [x] Command-line program
- [x] Searching files in parallel on a thread pool
- [x] Ignoring case
- [x] Filtering by file extension
- [x] Regular expressions
- [ ] Faster and safer regular expressions
- [x] Benchmarks against GNU grep
- [x] Faster search in many small files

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

CMake downloads [CLI11](https://github.com/CLIUtils/CLI11), which parses the arguments, and GoogleTest for the tests.

The tests also run the whole program. GitHub Actions runs them on every pull request:

| System | Compiler | Presets |
|---|---|---|
| Linux | Clang | `debug`, `release`, `asan` (memory errors and undefined behavior), `tsan` (data races) |
| Windows | Clang | `debug`, `release` |
| macOS | GCC | `debug`, `release` |
