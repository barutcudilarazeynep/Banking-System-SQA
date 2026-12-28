# White Box Code Analysis

Each analysis is **assigned** to one team member (the owner of that module). The assigned member must read it,
check it against the code and fill in the review line. Line numbers refer to the files in `src/`.
Test records: [TEST_CASES.md](TEST_CASES.md). Coverage figures: [COVERAGE.md](COVERAGE.md).

| Analysis | Assigned to | Techniques |
|---|---|---|
| 1. `session_login` (session.c) | Berra | basic blocks, CFG, paths, conditions, loop |
| 2. `do_withdrawal` (transaction.c) | Buse | basic blocks, CFG, paths, conditions, loop (`company_index`) |
| 3. `parse_amount` (validation.c) | Dilara | data flow, CFG, paths, conditions, loop (`utf8_length`) |

## 1. session_login — assigned to Berra

Reviewed by: not yet reviewed by the assigned member.

![CFG of session_login](cfg/session_login.png)

### Basic blocks
| Block | Lines | Content | Tests that visit it |
|---|---|---|---|
| B1 | 20 | already logged in? | all WB-L tests |
| B2 | 21 | return 0 | WB-L01 |
| B3 | 23 | admin? | WB-L02..L09 |
| B4 | 25-28 | start admin session | WB-L02 |
| B5 | 31 | owner is NULL? | WB-L03..L09 |
| B6 | 32 | return 0 | WB-L03 |
| B7 | 34 (i = 0) | loop start | WB-L04..L09 |
| B8 | 34 (i < count) | loop condition | WB-L04..L09 |
| B9 | 36-38 (first condition) | name compare | WB-L05..L09 |
| B10 | 38 (second condition) | usable account? | WB-L05, L06, L08, L09 |
| B11 | 40-43 | start standard session | WB-L05, L06 |
| B12 | 34 (i++) | next account | WB-L06..L09 |
| B13 | 47 | return 0 | WB-L04, L07, L08, L09 |

All 13 blocks are visited.

### Independent paths
Decisions, counting every atomic condition: 6, so the cyclomatic complexity is V(G) = 7.

| Path | Blocks | Test | Expected result |
|---|---|---|---|
| P1 | B1-B2 | WB-L01 | 0 (already logged in) |
| P2 | B1-B3-B4 | WB-L02 | 1 (admin) |
| P3 | B1-B3-B5-B6 | WB-L03 | 0 (no owner) |
| P4 | ...B5-B7-B8-B13 | WB-L04 | 0 (no accounts) |
| P5 | ...B8-B9-B10-B11 | WB-L05 | 1 |
| P6 | ...B8-B9-B12-B8...B13 | WB-L07 | 0 (no name matches) |
| P7 | ...B8-B9-B10-B12-B8...B13 | WB-L08, WB-L09 | 0 (account disabled / new) |

All 7 paths are feasible and tested.

### Condition coverage: `strcmp(...) == 0 && is_usable_account(account)` (line 38)
| Test | a: name equal | b: usable | Decision |
|---|---|---|---|
| WB-L07 | false | skipped (short circuit) | false |
| WB-L05 | true | true | true |
| WB-L08 | true | false | false |

Inside `is_usable_account`: `status == STATUS_ACTIVE && !created_this_session` (line 6)

| Test | c: active | d: not new | Decision |
|---|---|---|---|
| WB-L08 | false | skipped | false |
| WB-L05 | true | true | true |
| WB-L09 | true | false | false |

### Loop coverage (line 34)
| Iterations | Test |
|---|---|
| 0 | WB-L04 (no accounts) |
| 1 | WB-L05 (one account) |
| 2 | WB-L06 (match is the second of two) |
| many (3) | WB-L07 (no match, whole list) |

## 2. do_withdrawal — assigned to Buse

Reviewed by: not yet reviewed by the assigned member.

![CFG of do_withdrawal](cfg/do_withdrawal.png)

### Basic blocks
| Block | Lines | Tests that visit it |
|---|---|---|
| B1 | 90-91 | WB-W01..W11, WB-W13 |
| B2 | 91 (return) | WB-W01..W03 |
| B3 | 92-93 | WB-W04..W11, WB-W13 |
| B4 | 93 (return) | WB-W04..W08 |
| B5 | 94 | WB-W09..W11, WB-W13 |
| B6 | 95 | WB-W09 |
| B7 | 96-97 | WB-W10, WB-W11, WB-W13 |
| B8 | 97 (return) | WB-W10 |
| B9 | 100-102 | WB-W11, WB-W13 |
| B10 | 102 (withdrawn += amount) | WB-W11 (checked by WB-W12) |
| B11 | 103-104 | WB-W11, WB-W13 |

All 11 blocks are visited. WB-W12 and WB-W14 check the session total left by W11 and W13.

### Independent paths
Five decisions, so V(G) = 6.

| Path | Blocks | Tests | Result |
|---|---|---|---|
| P1 | B1-B2 | WB-W01, W02, W03 | not logged in / amount not positive / history full |
| P2 | B1-B3-B4 | WB-W04..W08 | not found / not owner / new / disabled / count limit |
| P3 | ...B3-B5-B6 | WB-W09 | TX_LIMIT |
| P4 | ...B5-B7-B8 | WB-W10 | TX_INSUFFICIENT |
| P5 | ...B7-B9-B10-B11 | WB-W11 | TX_OK, standard user |
| P6 | ...B7-B9-B11 | WB-W13 | TX_OK, administrator |

All 6 paths are feasible and tested.

### Condition coverage: `!s->is_admin && amount > limit - used` (function `over_limit`)
| Test | a: not admin | b: above remaining limit | Decision |
|---|---|---|---|
| WB-W13 | false | skipped (short circuit) | false |
| WB-W09 | true | true | true |
| WB-W11 | true | false | false |

### Loop coverage: `company_index` (called by `do_paybill`)
| Iterations | Test | Note |
|---|---|---|
| 0 | none | infeasible: the list has the constant length 3 |
| 1 | WB-C01 | EC, found at once |
| 2 | WB-C02 | CQ |
| many (3) | WB-C03, WB-C04 | FI; unknown code XX goes through the whole list |

The loop of `find_account`, used by this function, is exercised 0, 1, 2 and 3 times by WB-F00..F03.

## 3. parse_amount — assigned to Dilara

Reviewed by: not yet reviewed by the assigned member.

![CFG of parse_amount](cfg/parse_amount.png)

### Data flow: variables `lira` and `cents`
| Name | Line | Statement | Kind |
|---|---|---|---|
| l1 | 85 | `long lira = 0;` | Def |
| l2 | 93 | `lira = lira * 10 + digit;` | C-Use and Def |
| P | 94 | `if (lira > AMOUNT_CAP_LIRA)` | P-Use |
| l3 | 95 | `lira = AMOUNT_CAP_LIRA;` | Def |
| d1 | 86 | `long cents = 0;` | Def |
| d2 | 104 | `cents = digit * 10;` | Def |
| d3 | 107 | `cents += digit;` | C-Use and Def |
| U | 114 | `*kurus = lira * 100 + cents;` | C-Use of lira and cents |

| Definition-use pair | Test and input | Note |
|---|---|---|
| l1 → l2 | V30 `"0"` | |
| l1 → U | — | infeasible: the guard ensures at least one digit, so l2 always redefines lira |
| l2 → P (false) | V30 `"0"` | |
| l2 → P (true) | V36 `"999999999999999999999"` | |
| l2 → l2 | V32 `"12.5"` | second digit |
| l2 → U | V30 `"0"` | |
| l3 → l2 | V36 | more digits after the cap |
| l3 → U | V36 | cap on the last digit |
| d1 → U | V30 `"0"` | no decimal point |
| d1 → d3 | — | infeasible: d2 is always executed before d3 |
| d2 → d3 | V31 `"0.01"` | |
| d2 → U | V32 `"12.5"` | one decimal digit |
| d3 → U | V31 `"0.01"` | |

| Criterion | Pairs required | Tests | Achieved |
|---|---|---|---|
| All-Defs | one use for each of l1, l2, l3, d1, d2, d3 | V30, V31, V36 | 6 of 6 definitions |
| All-Uses | every feasible pair above | V30, V31, V32, V36 | all feasible pairs |
| All C-Uses / Some P-Uses | every feasible pair ending in l2, d3 or U | V30, V31, V32, V36 | all |
| All P-Uses / Some C-Uses | l2→P; for definitions without a P-use (l1, l3, d1, d2, d3) one C-use | V30, V31, V36 | all |
| All P-Uses | l2→P, both outcomes | V30, V36 | all |

### Paths
Seven decisions (the compound guard counted once), so V(G) = 8 for the displayed CFG; counting its three conditions separately gives V(G) = 10.

| Path | Meaning | Test |
|---|---|---|
| Q1 | guard rejects | V38 `"abc"` |
| Q2 | digits only | V30 |
| Q3 | cap applied | V36 |
| Q4 | point with no digit | V41 `"5."` |
| Q5 | one decimal digit | V32 |
| Q6 | two decimal digits | V31 |
| Q7 | extra text at the end | V42 `"5.123"`, V43 `"5,50"` |
| Q8 | loop body never entered | infeasible: the guard already requires a digit |

### Condition coverage: guard `text == NULL || kurus == NULL || !isdigit(text[0])` (line 89)
| Test | a | b | c | Decision |
|---|---|---|---|---|
| V44 | true | skipped | skipped | true |
| V45 | false | true | skipped | true |
| V38 | false | false | true | true |
| V31 | false | false | false | false |

### Loop coverage: `utf8_length` (validation.c)
| Loop | 0 iterations | 1 | 2 | many |
|---|---|---|---|---|
| outer `while` (characters) | infeasible: an empty name is rejected before the call | V10 `"A"` | V23 `"Al"` | V15 `"Ali Can"` |
| inner `for` (continuation bytes) | V10 (ASCII) | V20 (ş) | V93 (€) | V94 (4-byte emoji, 3 iterations) |
