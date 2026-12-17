# duckdb-fortune

A learning project: a C++ DuckDB extension for reading [fortune](https://en.wikipedia.org/wiki/Fortune_(Unix)) files, which are text files of quotes separated by a line containing only `%`.

The goal is to go from [duckdb/extension-template](https://github.com/duckdb/extension-template) to a working table function:

```sql
SELECT id, content FROM read_fortune('test/data/sample.fortune') ORDER BY id;
```

The evening-by-evening work plan is in [duckdb-fortune-plan.md](duckdb-fortune-plan.md) (in Russian).

## Status

The template has been renamed to `fortune`. So far the extension only contains the template's demo functions `fortune(VARCHAR)` and `fortune_openssl_version(VARCHAR)`. `read_fortune` is not implemented yet.

The DuckDB submodule tracks the 2.0 branch (`v2.0.1`).

## Building

With Docker (the container runs with your uid/gid, and the ccache cache lives on the host):

```bash
docker/dev.sh                                   # shell inside the container
CMAKE_BUILD_PARALLEL_LEVEL=4 docker/dev.sh make # or build directly
```

On the host you need `build-essential cmake ninja-build ccache python3 libssl-dev`, then run `GEN=ninja make`.

Build outputs:

- `build/release/duckdb`: the CLI
- `build/release/test/unittest`: the SQL test runner
- `build/release/extension/fortune/fortune.duckdb_extension`: the loadable extension

## Running

In DuckDB 2.0 the extension is not linked into the CLI you build, so it has to be loaded explicitly. Run from the repository root:

```bash
./build/release/duckdb -unsigned
```

```sql
LOAD 'build/release/extension/fortune/fortune.duckdb_extension';
SELECT fortune('Jane');
```

`-unsigned` is needed because a local build is not signed.

## Tests

```bash
make test                                            # all tests in test/sql
./build/release/test/unittest test/sql/fortune.test  # a single file
```
