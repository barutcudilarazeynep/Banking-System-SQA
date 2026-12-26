#!/bin/bash
# Runs every test with one command:   bash run_all_tests.sh
#   --unit-only   only the module tests and the random tests
# Logs are written to results/logs/. Exit code is 0 only if everything passes.
cd "$(dirname "$0")" || exit 1
CC=${CC:-gcc}
FLAGS="-std=gnu11 -Wall -Wextra -Isrc -Itests/unit"
LOGS=results/logs
mkdir -p $LOGS
build=$(mktemp -d)
status=0

unit() {   # name, source files
    name=$1; shift
    if ! $CC $FLAGS "$@" -o "$build/$name.exe"; then
        echo "$name: BUILD FAILED"; status=1; return
    fi
    work=$(mktemp -d)                      # every test program starts in an empty folder
    (cd "$work" && $RUN "$build/$name.exe") > "$LOGS/$name.log" 2>&1 || status=1
    rm -rf "$work"
    pass=$(grep -c '| PASS' "$LOGS/$name.log"); fail=$(grep -c '| FAIL' "$LOGS/$name.log")
    echo "$name: $pass passed, $fail failed"
    grep '| FAIL' "$LOGS/$name.log"
}

echo "== Module tests =="
unit validation  tests/unit/test_validation.c src/validation.c
unit file_io     tests/unit/test_file_io.c src/file_io.c src/validation.c
unit account     tests/unit/test_account.c src/account.c src/session.c src/validation.c
unit transaction tests/unit/test_transaction.c src/transaction.c src/account.c src/session.c src/validation.c
echo "== Random tests (fixed seeds) =="
unit random      tests/unit/test_random.c src/validation.c

if [ "$1" != "--unit-only" ]; then
    echo "== White-box tests =="
    unit whitebox tests/unit/test_whitebox.c src/transaction.c src/account.c src/session.c src/validation.c

    if $CC -std=gnu11 -Wall -Wextra -Isrc src/*.c -o "$build/bank.exe"; then
        for level in system acceptance; do
            echo "== ${level^} tests =="
            bash tools/run_cases.sh "$build/bank.exe" results/$level tests/$level/* | tee $LOGS/$level.log
            [ "${PIPESTATUS[0]}" = 0 ] || status=1
        done
    else
        echo "program: BUILD FAILED"; status=1
    fi
fi

rm -rf "$build"
total_pass=0; total_fail=0
names="validation file_io account transaction random"
[ "$1" != "--unit-only" ] && names="$names whitebox system acceptance"
for n in $names; do
    total_pass=$((total_pass + $(grep -c '| PASS' $LOGS/$n.log)))
    total_fail=$((total_fail + $(grep -c '| FAIL' $LOGS/$n.log)))
done
echo
echo "TOTAL: $total_pass passed, $total_fail failed"
[ $status = 0 ] && echo "ALL TESTS PASSED" || echo "SOME TESTS FAILED"
exit $status
