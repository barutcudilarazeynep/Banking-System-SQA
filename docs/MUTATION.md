# Mutation Testing

Run with `bash tools/run_mutants.sh`. Every mutant is one changed line in a fresh copy of the same original
program, run with the same suite and the same start data. A test kills a mutant when it passes on the original
and fails on the mutant. Saved changes and logs: `results/mutation/M0x.diff`, `M0x.log`.

- **Initial suite:** the module tests and the random tests (`run_all_tests.sh --unit-only`, 297 tests).
- **Final suite:** the initial suite plus white box, system and acceptance tests (357 tests).
- **Baseline:** the original program passes all 357 tests.

| ID | Type | Assigned to | File | Change | Initial | Final | Observable difference and killing tests |
|---|---|---|---|---|---|---|---|
| M01 | value | Dilara | common.h | `MAX_NAME_CHARS 20` → `21` | killed | killed | a 21 character name is accepted: TC-N04, V12 |
| M02 | decision | Dilara | file_io.c | `balance > MAX_BALANCE` → `>=` | killed | killed | a file with 99999.99 cannot be loaded: F06-F10, ST-03, ST-04 |
| M03 | statement | Dilara | file_io.c | `qsort(...)` removed | killed | killed | accounts.csv is not in number order: F41, F44, F51, F62, ST-14 |
| M04 | value | Berra | account.c | new account `transaction_count = 1` → `0` | killed | killed | saved count is one too small: TC-C03, ST-05, ST-12, ST-14, AT-02 |
| M05 | decision | Berra | account.c | `balance > MAX_BALANCE` → `>=` | killed | killed | 99999.99 as initial balance is refused: TC-C06, TC-C11 |
| M06 | statement | Berra | account.c | `account->status = STATUS_DISABLED;` removed | killed | killed | account stays active: TC-S02-S04, ST-05, AT-02 |
| M07 | value | Buse | transaction.c | `amount <= 0` → `<= 1` | killed | killed | 0.01 is refused: TC-A02, TC-P02-P06, TC-T02-T07, ST-03, ST-04 and others |
| M08 | decision | Buse | transaction.c | withdrawal `amount > balance - fee` → `>=` | killed | killed | cannot withdraw down to zero: TC-W04, ST-04 |
| M09 | statement | Buse | transaction.c | `dst->balance += amount;` removed | killed | killed | the target receives nothing: TC-E05, TC-T01, TC-R01, ST-02, ST-03, ST-15, AT-01 |

The full list of killing tests is in `results/mutation/results.txt`.

**Authors:** the assignment asks for the author of every mutant. The names above are the members the mutants
are assigned to (the owner of the changed module). Each member has to run and understand her three mutants,
or replace them with her own, before being recorded as their author.

## Scores
M = 9 valid mutants, E = 0 equivalent mutants.

| | Killed (K) | Score 100 × K / (M − E) |
|---|---|---|
| Initial | 9 | 100% |
| Final | 9 | 100% |

The score did not change because the module tests already killed every mutant, so no test had to be added for a
survivor. No mutant is equivalent: each one changes the output for at least one permitted input, shown by the
tests above.

## Windows run, 28 December 2026
Dilara ran `bash tools/run_mutants.sh` on Windows: baseline 357 passed, 0 failed; initial and final scores 9/9.
Screenshot: `results/mutation/windows_recheck_2026-12-28.png`.
