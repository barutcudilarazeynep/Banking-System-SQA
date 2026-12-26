#!/bin/bash
# Mutation testing:   bash tools/run_mutants.sh
# Each mutant is one changed line in a fresh copy of the same original program.
#   initial score: module and random tests only
#   final score:   the whole test suite
cd "$(dirname "$0")/.." || exit 1
OUT=results/mutation
rm -rf $OUT; mkdir -p $OUT

copy() { d=$(mktemp -d); cp -r src tests tools run_all_tests.sh "$d"; echo "$d"; }

echo "Baseline (original program)..."
base=$(copy)
(cd "$base" && bash run_all_tests.sh > baseline.txt 2>&1) || { echo "Baseline FAILED"; cat "$base/baseline.txt"; exit 1; }
tail -2 "$base/baseline.txt" | tee $OUT/baseline.txt
rm -rf "$base"

echo "ID | type | assigned to | file | change | initial | final | tests that kill it" | tee $OUT/results.txt

mutant() {   # id, type, author, file, sed expression, description
    d=$(copy)
    sed -i "$5" "$d/$4"
    diff "$4" "$d/$4" > "$OUT/$1.diff"
    if [ "$(grep -c '^<' $OUT/$1.diff)" != 1 ]; then
        echo "$1 | INVALID: not exactly one changed line" | tee -a $OUT/results.txt; rm -rf "$d"; return
    fi
    if ! (cd "$d" && ${CC:-gcc} -std=gnu11 -Isrc src/*.c -o m.exe); then
        echo "$1 | INVALID: does not compile" | tee -a $OUT/results.txt; rm -rf "$d"; return
    fi
    if (cd "$d" && bash run_all_tests.sh --unit-only > "initial.txt" 2>&1); then initial=SURVIVED; else initial=KILLED; fi
    if (cd "$d" && bash run_all_tests.sh > "final.txt" 2>&1); then final=SURVIVED; else final=KILLED; fi
    cp "$d/final.txt" "$OUT/$1.log"
    killers=$(grep '| FAIL' "$d/final.txt" | awk '{print $1}' | sort -u | tr '\n' ' ')
    echo "$1 | $2 | $3 | $4 | $6 | $initial | $final | $killers" | tee -a $OUT/results.txt
    rm -rf "$d"
}

mutant M01 value     Dilara src/common.h      's/#define MAX_NAME_CHARS 20 /#define MAX_NAME_CHARS 21 /'   "name limit 20 -> 21"
mutant M02 decision  Dilara src/file_io.c     's/a->balance > MAX_BALANCE) return 0/a->balance >= MAX_BALANCE) return 0/' "loaded balance > max -> >="
mutant M03 statement Dilara src/file_io.c     '/^ *qsort(bank->accounts/d'                                  "accounts not sorted before saving"
mutant M04 value     Berra  src/account.c     's/account->transaction_count = 1;/account->transaction_count = 0;/' "new account count 1 -> 0"
mutant M05 decision  Berra  src/account.c     's/balance > MAX_BALANCE)/balance >= MAX_BALANCE)/'           "initial balance > max -> >="
mutant M06 statement Berra  src/account.c     '/account->status = STATUS_DISABLED;/d'                       "disable does not set status"
mutant M07 value     Buse   src/transaction.c 's/amount <= 0) return TX_BAD_AMOUNT/amount <= 1) return TX_BAD_AMOUNT/' "smallest amount 0 -> 1"
mutant M08 decision  Buse   src/transaction.c '/^TxStatus do_withdrawal/,/^TxStatus do_deposit/s/amount > a->balance - fee/amount >= a->balance - fee/' "withdrawal funds > -> >="
mutant M09 statement Buse   src/transaction.c '/dst->balance += amount;/d'                                  "target balance not increased"

awk -F' [|] ' 'NR>1 { m++; if ($6=="KILLED") i++; if ($7=="KILLED") f++ }
    END { printf "Valid mutants %d, equivalent 0\nInitial score: %d/%d = %.0f%%\nFinal score: %d/%d = %.0f%%\n", m, i, m, 100*i/m, f, m, 100*f/m }' \
    $OUT/results.txt | tee $OUT/score.txt
