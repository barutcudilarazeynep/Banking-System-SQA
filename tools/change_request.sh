#!/bin/bash
# Controlled requirement change (assignment 7.3):
#   CR-01: the session withdrawal limit changes from 500.00 TL to 750.00 TL.
# Everything happens in a temporary copy, so the submitted rules stay unchanged.
# Usage: bash tools/change_request.sh
cd "$(dirname "$0")/.." || exit 1
OUT=$PWD/results/change_request
rm -rf "$OUT"; mkdir -p "$OUT"
copy=$(mktemp -d)
cp -r src tests tools run_all_tests.sh "$copy"

# 1. change the requirement in the copy
sed -i 's/#define LIMIT_WITHDRAWAL 50000L   \/\* 500.00 TL/#define LIMIT_WITHDRAWAL 75000L   \/* 750.00 TL/' "$copy/src/common.h"
diff -r src "$copy/src" | sed "s#$copy#changed#g" > "$OUT/code_change.diff"
[ -s "$OUT/code_change.diff" ] || { echo "The change was not applied"; exit 1; }

# 2. the old tests: the ones that depend on 500.00 TL must fail
(cd "$copy" && bash run_all_tests.sh > old_tests.txt 2>&1)
grep -E '\| FAIL|^TOTAL' "$copy/old_tests.txt" > "$OUT/before_test_update.txt"

# 3. update only the affected tests
t="$copy/tests/unit/test_transaction.c"
sed -i '/TC-E02/{s/TC-E02 withdraw 300.01/TC-E02 withdraw 550.01/;s/30001/55001/}' "$t"
sed -i '/TC-W01\|TC-W05/s/50000/75000/' "$t"
sed -i '/TC-PR05/s/50001/75001/' "$t"
sed -i '/TC-W04/{s/50005/75005/;s/50000/75000/}' "$t"
sed -i 's/BAL(0) = 50004;/BAL(0) = 75004;/' "$t"

s=$copy/tests/system
sed -i 's/^300.01\(\r\?\)$/550.01\1/' "$s/ST-02/input.txt"
sed -i 's/^200\(\r\?\)$/450\1/' "$s/ST-03/input.txt"
sed -i 's/00003,Ali,A,399.80/00003,Ali,A,149.80/' "$s/ST-03/expected_accounts.csv"
sed -i 's/withdrawal,00003,,,200.00,/withdrawal,00003,,,450.00,/' "$s/ST-03/expected_transactions.csv"
diff -r tests "$copy/tests" | sed "s#$copy#changed#g" > "$OUT/test_change.diff"

# 4. run again with the updated tests
(cd "$copy" && bash run_all_tests.sh > new_tests.txt 2>&1)
new=$?
grep -E '\| FAIL|^TOTAL|^ALL|^SOME' "$copy/new_tests.txt" > "$OUT/after_test_update.txt"
rm -rf "$copy"

# 5. the original program was never touched: run its tests once more
bash run_all_tests.sh > "$OUT/original_again.txt" 2>&1
orig=$?

echo "Old tests with the new limit:";  cat "$OUT/before_test_update.txt" | cut -c1-110
echo "Updated tests:";                 cat "$OUT/after_test_update.txt"
echo "Original rules (500.00 TL):";    tail -2 "$OUT/original_again.txt"
[ $new = 0 ] && [ $orig = 0 ]
