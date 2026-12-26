#!/bin/bash
# Statement (line) and decision (branch) coverage with gcov, using all tests.
# Usage: bash tools/coverage.sh      Results: results/coverage/
cd "$(dirname "$0")/.." || exit 1
root=$PWD
OUT=$root/results/coverage
rm -rf "$OUT"; mkdir -p "$OUT"
b=$(mktemp -d)
FLAGS="-std=gnu11 -Isrc -Itests/unit --coverage"
MODULES="account session transaction validation file_io main"

for m in $MODULES; do gcc $FLAGS -c src/$m.c -o "$b/$m.o" || exit 1; done

link() {   # program name, test source, modules
    name=$1; test=$2; shift 2
    gcc $FLAGS -c "$test" -o "$b/t_$name.o" || exit 1
    objects=""; for m in "$@"; do objects="$objects $b/$m.o"; done
    gcc --coverage "$b/t_$name.o" $objects -o "$b/$name.exe" || exit 1
    (cd "$(mktemp -d)" && $RUN "$b/$name.exe" > /dev/null)
}
link validation  tests/unit/test_validation.c  validation
link file_io     tests/unit/test_file_io.c     file_io validation
link random      tests/unit/test_random.c      validation
link account     tests/unit/test_account.c     account session validation
link transaction tests/unit/test_transaction.c transaction account session validation
link whitebox    tests/unit/test_whitebox.c    transaction account session validation

gcc --coverage "$b"/{main,account,session,transaction,validation,file_io}.o -o "$b/bank.exe" || exit 1
bash tools/run_cases.sh "$b/bank.exe" "$b/out" tests/system/* tests/acceptance/* > "$OUT/system_tests.txt"

: > "$OUT/summary.txt"
for m in $MODULES; do                 # run from the project folder so gcov finds the sources
    gcov -b -c -o "$b/$m.o" "src/$m.c" > "$b/$m.txt" 2>/dev/null
    awk -v f="$m.c" '$0 ~ "^File .*" f "\047$" {on=1} on && /^(File|Lines|Branches|Taken)/ {print} on && /^$/ {exit}' "$b/$m.txt" >> "$OUT/summary.txt"
    mv "$m.c.gcov" "$OUT/"
    rm -f ./*.gcov
done
cat "$OUT/summary.txt"
