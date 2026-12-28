# Test Plan — Banking System

## 1. Scope
The command line program in `src/`: session, account, transaction, validation and file handling modules and
the console loop. Requirements: FR-01 to FR-10, GR-01 to GR-06, FS-01 to FS-03.

## 2. Risks
| ID | Risk | Effect | How it is tested |
|---|---|---|---|
| R1 | Money is calculated wrongly (fees, rounding) | wrong balances | integer kurus; boundary tests TC-W, TC-D, TC-T, TC-P; ST-02, ST-04 |
| R2 | A rejected command still changes data | lost money | "nothing changed" comparison of the whole bank and session (TC-W..PR), TC-R01 |
| R3 | A session limit can be passed | rule broken | inclusive limit tests TC-W01/02, TC-T01/02, TC-P01/02, ST-03 |
| R4 | The CSV file is damaged or cannot be loaded again | data loss | F20-F94, ST-09 to ST-13, ST-19 |
| R5 | Standard user uses another customer's account | security | TC-W08, TC-L07, ST-06 |
| R6 | Unusual input crashes the program | no service | ST-07, ST-18, ST-20, ST-22, RND-01 |
| R7 | Turkish letters are stored wrongly | name cannot log in | V20, V92, ST-12 |

## 3. Levels
| Level | What | Files |
|---|---|---|
| Unit | one function or module alone | test_validation.c, test_random.c, test_whitebox.c |
| Integration | modules working together and with real files | test_account.c, test_transaction.c, test_file_io.c |
| System | the whole program with typed console input; console text and both CSV files compared | tests/system/ |
| Acceptance | user stories of the two roles | tests/acceptance/ |

Acceptance criteria:
- **AT-01, standard customer:** I can deposit, pay a bill and send money from my account, and after logout
  the balances (fees included) and the history match what I did.
- **AT-02, administrator:** I can open, block, change and close accounts; a blocked customer cannot log in the
  next day and a new customer can use the account.

## 4. Techniques, input selection and completion criteria
| Technique | How inputs are chosen | Complete when |
|---|---|---|
| Functionality coverage | each requirement split into rules (RTM.md) | every rule has at least one executed test |
| Equivalence partitioning | one value per valid class and per reason for rejection (table below) | every class has a representative |
| Boundary value analysis | just below, at and just above each limit | each limit in section 5 is covered |
| Robustness / shotgun | malformed input, broken files, 1000 random strings and 1000 random operations with fixed seeds | no crash, no invariant broken |
| Output coverage | messages, account records and history rows treated separately | every reachable output class appears |
| White box | chosen from the code (WHITE_BOX.md) | statement and decision coverage measured, gaps explained |
| Mutation | one value, decision and statement mutant per member | all 9 run on the initial and final suite |
| Regression | a test for every defect found | it fails before the fix and passes after it |

**Gray box:** knowing that names are copied into a fixed array led to V22; knowing the line buffers led to
F38, F39 and ST-18; knowing the array limits led to TC-C20, TC-C21 and TC-H02; knowing how the count is read
back from the file led to F80-F85 and ST-13.

## 5. Partitions and boundaries
| Input | Valid classes | Invalid classes | Boundaries tested |
|---|---|---|---|
| Command | the 10 command words | other word, capital letters, empty | — |
| Mode | admin, standard | other word | — |
| Account ID | 5 digits | wrong length, letter, 00000, empty | 00000, 00001, 99999, 4 and 6 digits |
| Owner name | 1-20 characters, inner spaces, Turkish letters | empty, only spaces, comma, quote, line break, broken UTF-8 | 0, 1, 20, 21 characters |
| Amount | digits, 1 or 2 decimals | text, sign, comma, 3 decimals, missing digits | 0, 0.01, 99999.99, 100000.00, 100000.09/100000.10 (deposit with fee), 100001, 500000, very long |
| Company | EC, CQ, FI | other, lower case | — |
| Balance after command | 0.00 to 99999.99 | below, above | 0.00 and one kurus short; maximum and one kurus above |
| Session limits | up to the limit | above | limit and limit + 0.01, also reached by several commands |
| Transaction count | 0 to 999999999 | negative, text, too large | 999999998, 999999999, 1000000000 |
| accounts.csv | correct records | missing file, wrong header, bad field, duplicate, long line, NUL byte | — |

## 6. Expected results
Expected values are written from the requirements before the run (for example 1500.00 − 350.00 − 0.15 =
1149.85 in the worked example). Random tests use an independent check (`oracle` in test_random.c) or rules
that must always hold (balances stay in range, rejected operations change nothing, limits are not passed).

## 7. Output coverage
- **Console messages:** all success messages and every error that can be produced through the console appear
  in the expected files of the system tests. Not reachable through the console: "Account list is full." (only
  99999 account numbers exist), "Error: please login first." (the program answers "Login required." first) and
  "Error: unknown status.". "Session history is full." needs 10000 changes and is checked at module level.
- **Account records:** both status values (A, D) and both plans (SP, NP).
- **History:** all eight command types that are written (ST-02, ST-03, ST-04, ST-05).

## 8. Running the tests
`bash run_all_tests.sh` builds everything, gives every test program and every console case its own empty
folder with fresh start data, compares the results and writes `results/logs/`.

## 9. Test environment
GCC, Bash. The result files in this package were produced on Linux. The tests were also run on Windows with Git Bash
and GCC on 28 December 2026.
