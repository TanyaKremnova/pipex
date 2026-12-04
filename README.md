# pipex

`pipex` is a small C project that recreates the behavior of a simple shell
pipeline with two commands. It reads from an input file, sends the first
command's output through a pipe to the second command, and writes the result
to an output file.

The equivalent shell operation is:

```sh
< infile command1 | command2 > outfile
```

The program creates two child processes and connects their standard input and
output with a Unix pipe. Commands are looked up using the `PATH` environment
variable.

## Requirements

- A Unix-like operating system
- `make`
- A C compiler (`cc` by default)

## Build

From the project directory, run:

```sh
make
```

This builds the `pipex` executable. To remove the executable and generated
object files, run `make fclean`.

## Usage

```sh
./pipex infile "command1 arguments" "command2 arguments" outfile
```

For example:

```sh
./pipex input.txt "grep hello" "wc -l" output.txt
```

This searches `input.txt` for lines containing `hello`, counts the matching
lines, and writes the count to `output.txt`. The output file is created if it
does not exist and truncated if it already exists.

Commands are split on spaces. Shell features such as quoting within a command,
variable expansion, and wildcard expansion are not interpreted by `pipex`.

## Tests

After building with `make`, the following shell snippet checks that both
commands run in sequence, that the output file is overwritten, and that an
invalid number of arguments is rejected:

```sh
set -eu

tmpdir=$(mktemp -d)
trap 'rm -rf "$tmpdir"' EXIT

printf 'alpha\nbeta\nalpha\n' > "$tmpdir/input.txt"
printf 'old contents\n' > "$tmpdir/output.txt"

./pipex "$tmpdir/input.txt" "grep alpha" "tr a-z A-Z" "$tmpdir/output.txt"
printf 'ALPHA\nALPHA\n' > "$tmpdir/expected.txt"
diff -u "$tmpdir/expected.txt" "$tmpdir/output.txt"

if ./pipex "$tmpdir/input.txt" "cat" 2>/dev/null; then
    echo "Expected invalid arguments to fail" >&2
    exit 1
fi

echo "All tests passed"
```
