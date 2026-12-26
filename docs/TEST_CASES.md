# Test Case Records

357 test cases, 357 passed, 0 failed. Expected and actual results are copied from the logs in `results/logs/` produced by `bash run_all_tests.sh`.

Levels: Unit = one function or module alone; Integration = a module together with the modules or files it uses; System = the whole program driven through the console; Acceptance = a user story for one role.

For module tests the "input / call" column shows the C expression of the check. Numbers in brackets are the enum or kurus values.

## V01 to V08 — Account number format

- **Requirements:** GR-01  **Level:** Unit  **Technique:** Equivalence partitioning, boundary values
- **Objective:** check account number format
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| V01 | `is_valid_account_id("00001")` | 1 (1) | 1 | PASS |
| V02 | `is_valid_account_id("99999")` | 1 (1) | 1 | PASS |
| V03 | `is_valid_account_id("00000")` | 0 (0) | 0 | PASS |
| V04 | `is_valid_account_id("1234")` | 0 (0) | 0 | PASS |
| V05 | `is_valid_account_id("123456")` | 0 (0) | 0 | PASS |
| V06 | `is_valid_account_id("12X45")` | 0 (0) | 0 | PASS |
| V07 | `is_valid_account_id("")` | 0 (0) | 0 | PASS |
| V08 | `is_valid_account_id(NULL)` | 0 (0) | 0 | PASS |

## V10 to V23 — Owner name rules

- **Requirements:** GR-01  **Level:** Unit  **Technique:** Boundary values (0, 1, 20, 21 characters); gray box (fixed 81 byte array, V22)
- **Objective:** check owner name rules
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| V10 | `is_valid_name("A")` | 1 (1) | 1 | PASS |
| V11 | `is_valid_name("abcdefghijklmnopqrst")` | 1 (1) | 1 | PASS |
| V12 | `is_valid_name("abcdefghijklmnopqrstu")` | 0 (0) | 0 | PASS |
| V13 | `is_valid_name("")` | 0 (0) | 0 | PASS |
| V14 | `is_valid_name("   ")` | 0 (0) | 0 | PASS |
| V15 | `is_valid_name("Ali Can")` | 1 (1) | 1 | PASS |
| V16 | `is_valid_name("Ali,Can")` | 0 (0) | 0 | PASS |
| V17 | `is_valid_name("Ali\"Can")` | 0 (0) | 0 | PASS |
| V18 | `is_valid_name("Ali\n")` | 0 (0) | 0 | PASS |
| V19 | `is_valid_name("Ali\r")` | 0 (0) | 0 | PASS |
| V20 | `is_valid_name("Ay\xC5\x9F" "e")` | 1 (1) | 1 | PASS |
| V21 | `is_valid_name(NULL)` | 0 (0) | 0 | PASS |
| V22 | `is_valid_name(overflow)` | 0 (0) | 0 | PASS |
| V23 | `is_valid_name("Al")` | 1 (1) | 1 | PASS |

## V24 to V95 — Invalid and valid UTF-8 byte sequences in names

- **Requirements:** GR-01, FS-01  **Level:** Unit  **Technique:** Regression, robustness
- **Objective:** check invalid and valid UTF-8 byte sequences in names
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| V24 | `is_valid_name("\x80")` | 0 (0) | 0 | PASS |
| V25 | `is_valid_name("Ali\xC5")` | 0 (0) | 0 | PASS |
| V26 | `is_valid_name("Ay\x9F" "e")` | 0 (0) | 0 | PASS |
| V27 | `is_valid_name("\xC0\xAF")` | 0 (0) | 0 | PASS |
| V28 | `is_valid_name("\xE0\x80\x80")` | 0 (0) | 0 | PASS |
| V29 | `is_valid_name("\xED\xA0\x80")` | 0 (0) | 0 | PASS |
| V90 | `is_valid_name("\xF4\x90\x80\x80")` | 0 (0) | 0 | PASS |
| V91 | `is_valid_name("\xF0\x80\x80\x80")` | 0 (0) | 0 | PASS |
| V92 | `is_valid_name("\xC3\xA7\xC4\x9F\xC4\xB1\xC3\xB6\xC5\x9F\xC3\xBC\xC3\x87\xC4\x9E\xC4\xB0\xC3\x96\xC5\x9E\xC3\x9C")` | 1 (1) | 1 | PASS |
| V93 | `is_valid_name("\xE2\x82\xAC")` | 1 (1) | 1 | PASS |
| V94 | `is_valid_name("\xF0\x9F\x98\x80")` | 1 (1) | 1 | PASS |
| V95 | `is_valid_name("\xF5\x80\x80\x80")` | 0 (0) | 0 | PASS |

## V30 to V97 — Money text to kurus

- **Requirements:** GR-02, GR-03  **Level:** Unit  **Technique:** Equivalence partitioning, boundary values
- **Objective:** check money text to kurus
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| V30 | `amt("0")` | 0 (0) | 0 | PASS |
| V31 | `amt("0.01")` | 1 (1) | 1 | PASS |
| V32 | `amt("12.5")` | 1250 (1250) | 1250 | PASS |
| V33 | `amt("99999.98")` | 9999998 (9999998) | 9999998 | PASS |
| V34 | `amt("99999.99")` | 9999999 (9999999) | 9999999 | PASS |
| V35 | `amt("100000.00")` | 10000000 (10000000) | 10000000 | PASS |
| V36 | `amt("999999999999999999999")` | 100000000 (100000000) | 100000000 | PASS |
| V37 | `amt("")` | -1 (-1) | -1 | PASS |
| V38 | `amt("abc")` | -1 (-1) | -1 | PASS |
| V39 | `amt("-5")` | -1 (-1) | -1 | PASS |
| V40 | `amt(".5")` | -1 (-1) | -1 | PASS |
| V41 | `amt("5.")` | -1 (-1) | -1 | PASS |
| V42 | `amt("5.123")` | -1 (-1) | -1 | PASS |
| V43 | `amt("5,50")` | -1 (-1) | -1 | PASS |
| V44 | `amt(NULL)` | -1 (-1) | -1 | PASS |
| V45 | `parse_amount("5", NULL)` | 0 (0) | 0 | PASS |
| V46 | `(parse_amount("1x", &k), k)` | 777 (777) | 777 | PASS |
| V96 | `amt("100001.00")` | 10000100 (10000100) | 10000100 | PASS |
| V97 | `amt("500000")` | 50000000 (50000000) | 50000000 | PASS |

## V50 to V62 — Command words

- **Requirements:** FR-01, FR-10  **Level:** Unit  **Technique:** Equivalence partitioning
- **Objective:** check command words
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| V50 | `parse_command("login")` | CMD_LOGIN (1) | 1 | PASS |
| V51 | `parse_command("logout")` | CMD_LOGOUT (2) | 2 | PASS |
| V52 | `parse_command("withdrawal")` | CMD_WITHDRAWAL (3) | 3 | PASS |
| V53 | `parse_command("transfer")` | CMD_TRANSFER (4) | 4 | PASS |
| V54 | `parse_command("paybill")` | CMD_PAYBILL (5) | 5 | PASS |
| V55 | `parse_command("deposit")` | CMD_DEPOSIT (6) | 6 | PASS |
| V56 | `parse_command("create")` | CMD_CREATE (7) | 7 | PASS |
| V57 | `parse_command("delete")` | CMD_DELETE (8) | 8 | PASS |
| V58 | `parse_command("disable")` | CMD_DISABLE (9) | 9 | PASS |
| V59 | `parse_command("changeplan")` | CMD_CHANGEPLAN (10) | 10 | PASS |
| V60 | `parse_command("DEPOSIT")` | CMD_INVALID (0) | 0 | PASS |
| V61 | `parse_command("")` | CMD_INVALID (0) | 0 | PASS |
| V62 | `parse_command(NULL)` | CMD_INVALID (0) | 0 | PASS |

## V70 to V73 — Login mode words

- **Requirements:** FR-01  **Level:** Unit  **Technique:** Equivalence partitioning
- **Objective:** check login mode words
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| V70 | `is_valid_role("admin")` | 1 (1) | 1 | PASS |
| V71 | `is_valid_role("standard")` | 1 (1) | 1 | PASS |
| V72 | `is_valid_role("root")` | 0 (0) | 0 | PASS |
| V73 | `is_valid_role(NULL)` | 0 (0) | 0 | PASS |

## V80 to V85 — Company codes

- **Requirements:** FR-04  **Level:** Unit  **Technique:** Equivalence partitioning
- **Objective:** check company codes
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| V80 | `is_valid_company("EC")` | 1 (1) | 1 | PASS |
| V81 | `is_valid_company("CQ")` | 1 (1) | 1 | PASS |
| V82 | `is_valid_company("FI")` | 1 (1) | 1 | PASS |
| V83 | `is_valid_company("ec")` | 0 (0) | 0 | PASS |
| V84 | `is_valid_company("XX")` | 0 (0) | 0 | PASS |
| V85 | `is_valid_company(NULL)` | 0 (0) | 0 | PASS |

## F01 to F05 — Missing file and header

- **Requirements:** FS-01  **Level:** Integration  **Technique:** Equivalence partitioning
- **Objective:** check missing file and header
- **Preconditions:** The test writes the given text to a temporary CSV file in an empty folder

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| F01 | `load_accounts(&bank, "t_missing.csv", &line)` | FILE_OPEN_ERROR (1) | 1 | PASS |
| F02 | `load("")` | FILE_BAD_HEADER (2) | 2 | PASS |
| F03 | `load("id,owner\n")` | FILE_BAD_HEADER (2) | 2 | PASS |
| F04 | `load(H)` | FILE_OK (0) | 0 | PASS |
| F05 | `bank.account_count` | 0 (0) | 0 | PASS |

## F06 to F13 — Valid account records

- **Requirements:** FS-01, GR-01, GR-03  **Level:** Integration  **Technique:** Equivalence partitioning, boundary values
- **Objective:** check valid account records
- **Preconditions:** The test writes the given text to a temporary CSV file in an empty folder

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| F06 | `load(H "00001,Ali,A,0.00,SP,0\n00002,Veli,D,99999.99,NP,7\n")` | FILE_OK (0) | 0 | PASS |
| F07 | `bank.accounts[1].balance` | 9999999 (9999999) | 9999999 | PASS |
| F08 | `bank.accounts[1].status` | STATUS_DISABLED (1) | 1 | PASS |
| F09 | `bank.accounts[1].plan` | PLAN_NP (1) | 1 | PASS |
| F10 | `bank.accounts[1].transaction_count` | 7 (7) | 7 | PASS |
| F11 | `load("account_id,owner,status,balance,plan,transaction_count\r\n00001,Ali,A,1.00,SP,0\r\n")` | FILE_OK (0) | 0 | PASS |
| F12 | `load(H "00001,Ali,A,1.00,SP,0")` | FILE_OK (0) | 0 | PASS |
| F13 | `load_accounts(&bank, ".", &line) != FILE_OK` | 1 (1) | 1 | PASS |

## F20 to F39 — Unreadable records are rejected

- **Requirements:** FS-01, GR-06  **Level:** Integration  **Technique:** Equivalence partitioning, boundary values, robustness; gray box (line buffer, F38, F39)
- **Objective:** check unreadable records are rejected
- **Preconditions:** The test writes the given text to a temporary CSV file in an empty folder

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| F20 | `load(H "00000,Ali,A,1.00,SP,0\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F21 | `load(H "00001, ,A,1.00,SP,0\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F22 | `load(H "00001,Ali,X,1.00,SP,0\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F23 | `load(H "00001,Ali,A,100000.00,SP,0\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F24 | `load(H "00001,Ali,A,1.0,SP,0\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F25 | `load(H "00001,Ali,A,1,SP,0\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F26 | `load(H "00001,Ali,A,abc,SP,0\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F27 | `load(H "00001,Ali,A,ab.cd,SP,0\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F28 | `load(H "00001,Ali,A,1.00,XX,0\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F29 | `load(H "00001,Ali,A,1.00,SP,-1\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F30 | `load(H "00001,Ali,A,1.00,SP,\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F31 | `load(H "00001,Ali,A,1.00,SP,1000000000\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F32 | `load(H "00001,Ali,A,1.00,SP\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F33 | `load(H "00001,Ali,A,1.00,SP,0,x\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F34 | `load(H "\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F35 | `load(H "00001,Ali,A,1.00,SP,0\n00001,Veli,A,1.00,SP,0\n")` | FILE_DUPLICATE (4) | 4 | PASS |
| F36 | `line` | 3 (3) | 3 | PASS |
| F37 | `bank.account_count` | 0 (0) | 0 | PASS |
| F38 | `load(longline)` | FILE_BAD_RECORD (3) | 3 | PASS |
| F39 | `load_accounts(&bank, "t_acc.csv", &line)` | FILE_BAD_RECORD (3) | 3 | PASS |

## F40 to F44 — Save and reload the worked example

- **Requirements:** FS-01, FS-02, FS-03  **Level:** Integration  **Technique:** Output coverage
- **Objective:** check save and reload the worked example
- **Preconditions:** Three accounts loaded, then changed in memory; three history rows added

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| F40 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_OK (0) | 0 | PASS |
| F41 | `same("t_acc.csv", H "00001,Ahmet,A,1149.85,SP,3\n00002,Mehmet,A,400.00,NP,1\n00003,Ayse,D,50.00,SP,0\n")` | 1 (1) | 1 | PASS |
| F42 | `same("t_trx.csv", "command,account_id,target_id,owner,amount,company\n" "withdrawal,00001,,,200.00,\ntransfer,00001,00002,,100.00,\npaybill,00001,,,50.00,EC\n")` | 1 (1) | 1 | PASS |
| F43 | `load_accounts(&bank, "t_acc.csv", &line)` | FILE_OK (0) | 0 | PASS |
| F44 | `bank.accounts[0].balance` | 114985 (114985) | 114985 | PASS |

## F50 to F53 — Every history row type, removed account, header only

- **Requirements:** FS-01, FS-03  **Level:** Integration  **Technique:** Output coverage
- **Objective:** check every history row type, removed account, header only
- **Preconditions:** State left by F44

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| F50 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_OK (0) | 0 | PASS |
| F51 | `same("t_acc.csv", H "00001,Ahmet,A,1149.85,SP,3\n00002,Mehmet,A,400.00,NP,1\n")` | 1 (1) | 1 | PASS |
| F52 | `same("t_trx.csv", "command,account_id,target_id,owner,amount,company\n" "deposit,00001,,,0.05,\ncreate,00009,,Can,0.00,\ndelete,00003,,,,\ndisable,00002,,,,\nchangeplan,00001,,,,\n")` | 1 (1) | 1 | PASS |
| F53 | `same("t_trx.csv", "command,account_id,target_id,owner,amount,company\n")` | 1 (1) | 1 | PASS |

## F60 to F63 — A failed save keeps the old file

- **Requirements:** FS-01, FR-10  **Level:** Integration  **Technique:** Robustness
- **Objective:** check a failed save keeps the old file
- **Preconditions:** State left by F53; unusable paths

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| F60 | `save_files(&bank, "no_dir/a.csv", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F61 | `save_files(&bank, "t_acc.csv", "no_dir/t.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F62 | `same("t_acc.csv", H "00001,Ahmet,A,1149.85,SP,3\n00002,Mehmet,A,400.00,NP,1\n")` | 1 (1) | 1 | PASS |
| F63 | `save_files(&bank, ".", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |

## F70 to F74 — UTF-8 names in accounts.csv

- **Requirements:** FS-01, GR-01  **Level:** Integration  **Technique:** Regression
- **Objective:** check uTF-8 names in accounts.csv
- **Preconditions:** The test writes the given text to a temporary CSV file in an empty folder

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| F70 | `load(H "00001,Ay\x9F" "e,A,1.00,SP,0\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F71 | `line` | 2 (2) | 2 | PASS |
| F72 | `load(H "00001,Ay\xC5\x9F" "e,A,1.00,SP,0\n")` | FILE_OK (0) | 0 | PASS |
| F73 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_OK (0) | 0 | PASS |
| F74 | `same("t_acc.csv", H "00001,Ay\xC5\x9F" "e,A,1.00,SP,0\n")` | 1 (1) | 1 | PASS |

## F80 to F85 — Largest transaction count is saved and read again

- **Requirements:** FS-02  **Level:** Integration  **Technique:** Regression, boundary values
- **Objective:** check largest transaction count is saved and read again
- **Preconditions:** The test writes the given text to a temporary CSV file in an empty folder

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| F80 | `load(H "00001,Ali,A,1.00,SP,999999999\n")` | FILE_OK (0) | 0 | PASS |
| F81 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_OK (0) | 0 | PASS |
| F82 | `load_accounts(&bank, "t_acc.csv", &line)` | FILE_OK (0) | 0 | PASS |
| F83 | `bank.accounts[0].transaction_count` | MAX_TX_COUNT (999999999) | 999999999 | PASS |
| F84 | `load(H "00001,Ali,A,1.00,SP,99999999999999999999\n")` | FILE_BAD_RECORD (3) | 3 | PASS |
| F85 | `load(H "00001,Ali,A,1.00,SP,12a\n")` | FILE_BAD_RECORD (3) | 3 | PASS |

## F90 to F94 — Folders block the temporary and backup files

- **Requirements:** FS-01  **Level:** Integration  **Technique:** Fault injection
- **Objective:** check folders block the temporary and backup files
- **Preconditions:** Saved file with one account

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| F90 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F91 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F92 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F93 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F94 | `same("t_acc.csv", H "00001,Ali,A,1.00,SP,0\n")` | 1 (1) | 1 | PASS |

## F112 — Largest possible accounts file (99999 records)

- **Requirements:** FS-01  **Level:** Integration  **Technique:** Boundary values
- **Objective:** check largest possible accounts file (99999 records)
- **Preconditions:** All IDs 00001-99999 written to the file

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| F112 | `load_accounts(&bank, "t_acc.csv", &line)` | FILE_OK (0) | 0 | PASS |

## F95 to F111 — Missing arguments and impossible states

- **Requirements:** FS-01, FS-03  **Level:** Integration  **Technique:** Gray box, robustness
- **Objective:** check missing arguments and impossible states
- **Preconditions:** One loaded account

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| F95 | `load_accounts(NULL, "t_acc.csv", &line)` | FILE_OPEN_ERROR (1) | 1 | PASS |
| F96 | `load_accounts(&bank, NULL, &line)` | FILE_OPEN_ERROR (1) | 1 | PASS |
| F97 | `load_accounts(&bank, "t_acc.csv", NULL)` | FILE_OPEN_ERROR (1) | 1 | PASS |
| F98 | `save_files(NULL, "t_acc.csv", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F99 | `save_files(&bank, NULL, "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F100 | `save_files(&bank, "t_acc.csv", NULL)` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F101 | `save_files(&bank, "", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F102 | `save_files(&bank, "t_acc.csv", "")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F103 | `save_files(&bank, "t_acc.csv", "t_acc.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F104 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F105 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F106 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F107 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F108 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F109 | `save_files(&bank, "t_acc.csv", "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F110 | `save_files(&bank, longpath, "t_trx.csv")` | FILE_WRITE_ERROR (5) | 5 | PASS |
| F111 | `save_files(&bank, "t_acc.csv", longpath)` | FILE_WRITE_ERROR (5) | 5 | PASS |

## F113 to F114 — First save when no file exists

- **Requirements:** FS-01  **Level:** Integration  **Technique:** Equivalence partitioning
- **Objective:** check first save when no file exists
- **Preconditions:** No accounts or history file

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| F113 | `save_files(&bank, "t_new_a.csv", "t_new_h.csv")` | FILE_OK (0) | 0 | PASS |
| F114 | `same("t_new_a.csv", H "00001,Ali,A,1.00,SP,0\n")` | 1 (1) | 1 | PASS |

## TC-ID01 to TC-ID06 — Account number

- **Requirements:** GR-01  **Level:** Unit  **Technique:** Equivalence partitioning, boundary values
- **Objective:** check account number
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-ID01 | `is_valid_account_id("00001")` | 1 (1) | 1 | PASS |
| TC-ID02 | `is_valid_account_id("99999")` | 1 (1) | 1 | PASS |
| TC-ID03 | `is_valid_account_id("00000")` | 0 (0) | 0 | PASS |
| TC-ID04 | `is_valid_account_id("1234")` | 0 (0) | 0 | PASS |
| TC-ID05 | `is_valid_account_id("123456")` | 0 (0) | 0 | PASS |
| TC-ID06 | `is_valid_account_id("12X45")` | 0 (0) | 0 | PASS |

## TC-N01 to TC-N09 — Owner name

- **Requirements:** GR-01  **Level:** Unit  **Technique:** Equivalence partitioning, boundary values
- **Objective:** check owner name
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-N01 | `is_valid_name("")` | 0 (0) | 0 | PASS |
| TC-N02 | `is_valid_name("A")` | 1 (1) | 1 | PASS |
| TC-N03 | `is_valid_name("abcdefghijklmnopqrst")` | 1 (1) | 1 | PASS |
| TC-N04 | `is_valid_name("abcdefghijklmnopqrstu")` | 0 (0) | 0 | PASS |
| TC-N05 | `is_valid_name("   ")` | 0 (0) | 0 | PASS |
| TC-N06 | `is_valid_name("Ali Can")` | 1 (1) | 1 | PASS |
| TC-N07 | `is_valid_name("Ali,Can")` | 0 (0) | 0 | PASS |
| TC-N08 | `is_valid_name("Ali\"Can")` | 0 (0) | 0 | PASS |
| TC-N09 | `is_valid_name("Ali\nCan")` | 0 (0) | 0 | PASS |

## TC-N10 to TC-N13 — UTF-8 names

- **Requirements:** GR-01  **Level:** Unit  **Technique:** Regression
- **Objective:** check uTF-8 names
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-N10 | `is_valid_name("\x80")` | 0 (0) | 0 | PASS |
| TC-N11 | `is_valid_name("Ay\x9F" "e")` | 0 (0) | 0 | PASS |
| TC-N12 | `is_valid_name("Ali\xC5")` | 0 (0) | 0 | PASS |
| TC-N13 | `is_valid_name("Ay\xC5\x9F" "e \xC3\x87" "elik")` | 1 (1) | 1 | PASS |

## TC-AMT01 to TC-AMT13 — Money input

- **Requirements:** GR-02  **Level:** Unit  **Technique:** Equivalence partitioning, boundary values
- **Objective:** check money input
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-AMT01 | `parse_amount("0", &v) && v == 0` | 1 (1) | 1 | PASS |
| TC-AMT02 | `parse_amount("12", &v) && v == 1200` | 1 (1) | 1 | PASS |
| TC-AMT03 | `parse_amount("12.5", &v) && v == 1250` | 1 (1) | 1 | PASS |
| TC-AMT04 | `parse_amount("12.05", &v) && v == 1205` | 1 (1) | 1 | PASS |
| TC-AMT05 | `parse_amount("99999.99", &v) && v == MAX_BALANCE` | 1 (1) | 1 | PASS |
| TC-AMT06 | `parse_amount("", &v)` | 0 (0) | 0 | PASS |
| TC-AMT07 | `parse_amount("abc", &v)` | 0 (0) | 0 | PASS |
| TC-AMT08 | `parse_amount("-1", &v)` | 0 (0) | 0 | PASS |
| TC-AMT09 | `parse_amount("1.", &v)` | 0 (0) | 0 | PASS |
| TC-AMT10 | `parse_amount(".5", &v)` | 0 (0) | 0 | PASS |
| TC-AMT11 | `parse_amount("1.005", &v)` | 0 (0) | 0 | PASS |
| TC-AMT12 | `parse_amount("1,50", &v)` | 0 (0) | 0 | PASS |
| TC-AMT13 | `parse_amount("999999999999999999999", &v) && v > MAX_BALANCE` | 1 (1) | 1 | PASS |

## TC-C01 to TC-C11 — Create account

- **Requirements:** FR-06, FS-02, FS-03, GR-03  **Level:** Integration  **Technique:** Equivalence partitioning, boundary values
- **Objective:** check create account
- **Preconditions:** Accounts 00001 Ahmet A 1500.00 SP, 00002 Mehmet A 300.00 NP, 00003 Ayse D 50.00 SP; administrator session unless the input shows otherwise

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-C01 | `create("00004", "Ali", 0)` | ERR_NOT_ADMIN (1) | 1 | PASS |
| TC-C02 | `create("00004", "Ali", 0)` | RESULT_OK (0) | 0 | PASS |
| TC-C03 | `bank.account_count == 4 && bank.accounts[3].status == STATUS_ACTIVE && bank.accounts[3].plan == PLAN_SP && bank.accounts[3].transaction_count == 1` | 1 (1) | 1 | PASS |
| TC-C04 | `disable_account(&bank, &session, "00004", "Ali")` | ERR_NEW_ACCOUNT (10) | 10 | PASS |
| TC-C05 | `create("00004", "Veli", 0)` | ERR_ID_USED (5) | 5 | PASS |
| TC-C06 | `create("00005", "Ali", MAX_BALANCE)` | RESULT_OK (0) | 0 | PASS |
| TC-C07 | `create("00006", "Ali", MAX_BALANCE + 1)` | ERR_INVALID_BALANCE (4) | 4 | PASS |
| TC-C08 | `create("00006", "Ali", -1)` | ERR_INVALID_BALANCE (4) | 4 | PASS |
| TC-C09 | `create("00000", "Ali", 0)` | ERR_INVALID_ID (2) | 2 | PASS |
| TC-C10 | `create("00006", " ", 0)` | ERR_INVALID_OWNER (3) | 3 | PASS |
| TC-C11 | `bank.history_count == 2 && bank.history[0].command == CMD_CREATE` | 1 (1) | 1 | PASS |

## TC-C20 to TC-C25 — Full lists and standard-user rejection

- **Requirements:** FR-06, FR-07  **Level:** Integration  **Technique:** Boundary values, gray box (array limits)
- **Objective:** check full lists and standard-user rejection
- **Preconditions:** Accounts 00001 Ahmet A 1500.00 SP, 00002 Mehmet A 300.00 NP, 00003 Ayse D 50.00 SP; counts set to the limit where needed

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-C20 | `create("00009", "Ali", 0)` | ERR_FULL (6) | 6 | PASS |
| TC-C21 | `create("00009", "Ali", 0)` | ERR_HISTORY_FULL (7) | 7 | PASS |
| TC-C22 | `delete_account(&bank, &session, "00001", "Ahmet")` | ERR_HISTORY_FULL (7) | 7 | PASS |
| TC-C23 | `create("00009", "Ali", 0)` | ERR_NOT_ADMIN (1) | 1 | PASS |
| TC-C24 | `delete_account(&bank, &session, "00001", "Ahmet")` | ERR_NOT_ADMIN (1) | 1 | PASS |
| TC-C25 | `create("00009", "Ali", 0)` | RESULT_OK (0) | 0 | PASS |

## TC-DEL01 to TC-DEL06 — Delete account

- **Requirements:** FR-07  **Level:** Integration  **Technique:** Equivalence partitioning
- **Objective:** check delete account
- **Preconditions:** Accounts 00001 Ahmet A 1500.00 SP, 00002 Mehmet A 300.00 NP, 00003 Ayse D 50.00 SP; administrator session

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-DEL01 | `delete_account(&bank, &session, "00009", "Ali")` | ERR_NOT_FOUND (8) | 8 | PASS |
| TC-DEL02 | `delete_account(&bank, &session, "00001", "ahmet")` | ERR_OWNER_MISMATCH (9) | 9 | PASS |
| TC-DEL03 | `delete_account(&bank, &session, "00001", "Ahmet")` | RESULT_OK (0) | 0 | PASS |
| TC-DEL04 | `find_account(&bank, "00001") == NULL && bank.account_count == 2` | 1 (1) | 1 | PASS |
| TC-DEL05 | `create("00001", "Ali", 0)` | ERR_ID_USED (5) | 5 | PASS |
| TC-DEL06 | `delete_account(&bank, &session, "00003", "Ayse")` | RESULT_OK (0) | 0 | PASS |

## TC-S01 to TC-S04 — Disable account

- **Requirements:** FR-08, FS-02  **Level:** Integration  **Technique:** Equivalence partitioning, state transition
- **Objective:** check disable account
- **Preconditions:** Accounts 00001 Ahmet A 1500.00 SP, 00002 Mehmet A 300.00 NP, 00003 Ayse D 50.00 SP; administrator session

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-S01 | `disable_account(&bank, &session, "00001", "Ahmet")` | RESULT_OK (0) | 0 | PASS |
| TC-S02 | `bank.accounts[0].status == STATUS_DISABLED && bank.accounts[0].transaction_count == 1` | 1 (1) | 1 | PASS |
| TC-S03 | `disable_account(&bank, &session, "00001", "Ahmet")` | ERR_DISABLED (11) | 11 | PASS |
| TC-S04 | `bank.accounts[0].transaction_count == 1 && bank.history_count == 1` | 1 (1) | 1 | PASS |

## TC-PL01 to TC-PL05 — Change plan

- **Requirements:** FR-09  **Level:** Integration  **Technique:** Equivalence partitioning, state transition
- **Objective:** check change plan
- **Preconditions:** Accounts 00001 Ahmet A 1500.00 SP, 00002 Mehmet A 300.00 NP, 00003 Ayse D 50.00 SP

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-PL01 | `change_plan(&bank, &session, "00001", "Ahmet")` | RESULT_OK (0) | 0 | PASS |
| TC-PL02 | `bank.accounts[0].plan` | PLAN_NP (1) | 1 | PASS |
| TC-PL03 | `change_plan(&bank, &session, "00001", "Ahmet")` | ERR_PLAN (12) | 12 | PASS |
| TC-PL04 | `change_plan(&bank, &session, "00003", "Ayse")` | ERR_DISABLED (11) | 11 | PASS |
| TC-PL05 | `change_plan(&bank, &session, "00001", "Ahmet")` | ERR_NOT_ADMIN (1) | 1 | PASS |

## TC-L01 to TC-L09 — Login, permissions and logout

- **Requirements:** FR-01, FR-10, GR-04  **Level:** Integration  **Technique:** Equivalence partitioning
- **Objective:** check login, permissions and logout
- **Preconditions:** Accounts 00001 Ahmet A 1500.00 SP, 00002 Mehmet A 300.00 NP, 00003 Ayse D 50.00 SP

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-L01 | `session_login(&session, &bank, 0, "Ayse")` | 0 (0) | 0 | PASS |
| TC-L02 | `session_login(&session, &bank, 0, "ahmet")` | 0 (0) | 0 | PASS |
| TC-L03 | `session.logged_in` | 0 (0) | 0 | PASS |
| TC-L04 | `session_login(&session, &bank, 0, "Ahmet")` | 1 (1) | 1 | PASS |
| TC-L05 | `!session_login(&session, &bank, 1, NULL) && !session.is_admin` | 1 (1) | 1 | PASS |
| TC-L06 | `can_use_account(&session, &bank.accounts[0], NULL)` | 1 (1) | 1 | PASS |
| TC-L07 | `can_use_account(&session, &bank.accounts[1], NULL)` | 0 (0) | 0 | PASS |
| TC-L08 | `session_logout(&session) && session.withdrawn == 0` | 1 (1) | 1 | PASS |
| TC-L09 | `session_logout(&session)` | 0 (0) | 0 | PASS |

## TC-RG10 to TC-RG13 — Transaction count limit on admin commands

- **Requirements:** FS-02, GR-06  **Level:** Integration  **Technique:** Regression, boundary values
- **Objective:** check transaction count limit on admin commands
- **Preconditions:** Accounts 00001 Ahmet A 1500.00 SP, 00002 Mehmet A 300.00 NP, 00003 Ayse D 50.00 SP; 00001 has count 999999999

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-RG10 | `disable_account(&bank, &session, "00001", "Ahmet")` | ERR_COUNT_MAX (13) | 13 | PASS |
| TC-RG11 | `change_plan(&bank, &session, "00001", "Ahmet")` | ERR_COUNT_MAX (13) | 13 | PASS |
| TC-RG12 | `bank.accounts[0].status == STATUS_ACTIVE && bank.accounts[0].plan == PLAN_SP && bank.history_count == 0` | 1 (1) | 1 | PASS |
| TC-RG13 | `delete_account(&bank, &session, "00001", "Ahmet")` | RESULT_OK (0) | 0 | PASS |

## TC-F01 to TC-F02 — Fee per plan

- **Requirements:** GR-05  **Level:** Unit  **Technique:** Equivalence partitioning
- **Objective:** check fee per plan
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-F01 | `calculate_fee(PLAN_SP)` | 5 (5) | 5 | PASS |
| TC-F02 | `calculate_fee(PLAN_NP)` | 10 (10) | 10 | PASS |

## TC-E01 to TC-E05 — Worked example of section 4.3

- **Requirements:** FR-02, FR-03, FR-04, GR-04, GR-05  **Level:** Integration  **Technique:** Scenario
- **Objective:** check worked example of section 4.3
- **Preconditions:** Ahmet standard session. 00001 Ahmet 1500.00 SP, 00002 Mehmet 300.00 NP, 00003 Ayse 50.00 SP disabled, 00004 Ahmet 5000.00 NP; reset per group

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-E01 | `W("00001", 20000)` | TX_OK (0) | 0 | PASS |
| TC-E02 | `W("00001", 30001)` | TX_LIMIT (9), nothing changed | 9, nothing changed | PASS |
| TC-E03 | `T("00001", "00002", 10000)` | TX_OK (0) | 0 | PASS |
| TC-E04 | `P("00001", "EC", 5000)` | TX_OK (0) | 0 | PASS |
| TC-E05 | `BAL(0) == 114985 && BAL(1) == 40000 && bank.accounts[0].transaction_count == 3 && bank.accounts[1].transaction_count == 1 && bank.history_count == 3` | 1 (1) | 1 | PASS |

## TC-W01 to TC-W11 — Withdrawal

- **Requirements:** FR-02, GR-03, GR-04, GR-05, GR-06  **Level:** Integration  **Technique:** Boundary values, equivalence partitioning
- **Objective:** check withdrawal
- **Preconditions:** Ahmet standard session. 00001 Ahmet 1500.00 SP, 00002 Mehmet 300.00 NP, 00003 Ayse 50.00 SP disabled, 00004 Ahmet 5000.00 NP; reset per group

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-W01 | `W("00001", 50000)` | TX_OK (0) | 0 | PASS |
| TC-W02 | `W("00001", 1)` | TX_LIMIT (9), nothing changed | 9, nothing changed | PASS |
| TC-W03 | `W("00004", 1)` | TX_LIMIT (9), nothing changed | 9, nothing changed | PASS |
| TC-W04 | `W("00001", 50000) == TX_OK && BAL(0) == 0` | 1 (1) | 1 | PASS |
| TC-W05 | `W("00001", 50000)` | TX_INSUFFICIENT (10), nothing changed | 10, nothing changed | PASS |
| TC-W06 | `W("00001", 0)` | TX_BAD_AMOUNT (2), nothing changed | 2, nothing changed | PASS |
| TC-W07 | `W("99999", 1)` | TX_NOT_FOUND (5), nothing changed | 5, nothing changed | PASS |
| TC-W08 | `W("00002", 1)` | TX_NOT_OWNER (6), nothing changed | 6, nothing changed | PASS |
| TC-W09 | `W("00003", 1)` | TX_DISABLED (8), nothing changed | 8, nothing changed | PASS |
| TC-W10 | `W("00001", 1)` | TX_NEW_ACCOUNT (7), nothing changed | 7, nothing changed | PASS |
| TC-W11 | `W("00001", 1)` | TX_NOT_LOGGED_IN (1), nothing changed | 1, nothing changed | PASS |

## TC-D01 to TC-D07 — Deposit

- **Requirements:** FR-05, GR-03, GR-04, GR-05  **Level:** Integration  **Technique:** Boundary values
- **Objective:** check deposit
- **Preconditions:** Ahmet standard session. 00001 Ahmet 1500.00 SP, 00002 Mehmet 300.00 NP, 00003 Ayse 50.00 SP disabled, 00004 Ahmet 5000.00 NP; reset per group

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-D01 | `D("00001", 10000) == TX_OK && BAL(0) == 159995` | 1 (1) | 1 | PASS |
| TC-D02 | `D("00001", 100) == TX_OK && BAL(0) == MAX_BALANCE` | 1 (1) | 1 | PASS |
| TC-D03 | `D("00001", 6)` | TX_BALANCE_MAX (11), nothing changed | 11, nothing changed | PASS |
| TC-D04 | `D("00001", 4)` | TX_INSUFFICIENT (10), nothing changed | 10, nothing changed | PASS |
| TC-D05 | `D("00001", 5) == TX_OK && BAL(0) == 0` | 1 (1) | 1 | PASS |
| TC-D06 | `D("00001", 0)` | TX_BAD_AMOUNT (2), nothing changed | 2, nothing changed | PASS |
| TC-D07 | `D("00001", 5000000) == TX_OK && BAL(0) == 5149995` | 1 (1) | 1 | PASS |

## TC-T01 to TC-T09 — Transfer

- **Requirements:** FR-03, GR-03, GR-04, GR-05  **Level:** Integration  **Technique:** Boundary values, equivalence partitioning
- **Objective:** check transfer
- **Preconditions:** Ahmet standard session. 00001 Ahmet 1500.00 SP, 00002 Mehmet 300.00 NP, 00003 Ayse 50.00 SP disabled, 00004 Ahmet 5000.00 NP; reset per group

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-T01 | `T("00004", "00002", 100000) == TX_OK && BAL(3) == 399990 && BAL(1) == 130000` | 1 (1) | 1 | PASS |
| TC-T02 | `T("00001", "00002", 1)` | TX_LIMIT (9), nothing changed | 9, nothing changed | PASS |
| TC-T03 | `T("00001", "00001", 1)` | TX_SAME_ACCOUNT (4), nothing changed | 4, nothing changed | PASS |
| TC-T04 | `T("00001", "99999", 1)` | TX_NOT_FOUND (5), nothing changed | 5, nothing changed | PASS |
| TC-T05 | `T("00001", "00003", 1)` | TX_DISABLED (8), nothing changed | 8, nothing changed | PASS |
| TC-T06 | `T("00001", "00002", 1)` | TX_NEW_ACCOUNT (7), nothing changed | 7, nothing changed | PASS |
| TC-T07 | `T("00001", "00002", 1)` | TX_BALANCE_MAX (11), nothing changed | 11, nothing changed | PASS |
| TC-T08 | `T("00001", "00002", 96)` | TX_INSUFFICIENT (10), nothing changed | 10, nothing changed | PASS |
| TC-T09 | `T("00001", "00002", 0)` | TX_BAD_AMOUNT (2), nothing changed | 2, nothing changed | PASS |

## TC-P01 to TC-P08 — Bill payment

- **Requirements:** FR-04, GR-04, GR-05  **Level:** Integration  **Technique:** Boundary values, equivalence partitioning
- **Objective:** check bill payment
- **Preconditions:** Ahmet standard session. 00001 Ahmet 1500.00 SP, 00002 Mehmet 300.00 NP, 00003 Ayse 50.00 SP disabled, 00004 Ahmet 5000.00 NP; reset per group

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-P01 | `P("00004", "EC", 200000)` | TX_OK (0) | 0 | PASS |
| TC-P02 | `P("00004", "EC", 1)` | TX_LIMIT (9), nothing changed | 9, nothing changed | PASS |
| TC-P03 | `P("00004", "CQ", 1)` | TX_OK (0) | 0 | PASS |
| TC-P04 | `P("00004", "FI", 1)` | TX_OK (0) | 0 | PASS |
| TC-P05 | `P("00004", "XX", 1)` | TX_BAD_COMPANY (3), nothing changed | 3, nothing changed | PASS |
| TC-P06 | `P("00004", "ec", 1)` | TX_BAD_COMPANY (3), nothing changed | 3, nothing changed | PASS |
| TC-P07 | `P("00001", "EC", 96)` | TX_INSUFFICIENT (10), nothing changed | 10, nothing changed | PASS |
| TC-P08 | `P("00001", "EC", 0)` | TX_BAD_AMOUNT (2), nothing changed | 2, nothing changed | PASS |

## TC-A01 to TC-A05 — Administrator monetary commands

- **Requirements:** FR-01, GR-04  **Level:** Integration  **Technique:** Equivalence partitioning
- **Objective:** check administrator monetary commands
- **Preconditions:** Ahmet standard session. 00001 Ahmet 1500.00 SP, 00002 Mehmet 300.00 NP, 00003 Ayse 50.00 SP disabled, 00004 Ahmet 5000.00 NP; reset per group; session switched to administrator

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-A01 | `do_withdrawal(&bank, &s, "Ahmet", "00004", 60000) == TX_OK && BAL(3) == 439990 && s.withdrawn == 0` | 1 (1) | 1 | PASS |
| TC-A02 | `do_withdrawal(&bank, &s, "ahmet", "00004", 1)` | TX_NOT_OWNER (6), nothing changed | 6, nothing changed | PASS |
| TC-A03 | `W("00001", 1)` | TX_NOT_OWNER (6), nothing changed | 6, nothing changed | PASS |
| TC-A04 | `do_transfer(&bank, &s, "Ahmet", "00004", "00002", 150000) == TX_OK && s.transferred == 0` | 1 (1) | 1 | PASS |
| TC-A05 | `do_paybill(&bank, &s, "Ahmet", "00004", "EC", 250000) == TX_OK && s.paid[0] == 0` | 1 (1) | 1 | PASS |

## TC-PR01 to TC-PR05 — Error priority when two rules fail

- **Requirements:** GR-06  **Level:** Integration  **Technique:** Decision table
- **Objective:** check error priority when two rules fail
- **Preconditions:** Ahmet standard session. 00001 Ahmet 1500.00 SP, 00002 Mehmet 300.00 NP, 00003 Ayse 50.00 SP disabled, 00004 Ahmet 5000.00 NP; reset per group

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-PR01 | `W("00001", 0)` | TX_NOT_LOGGED_IN (1), nothing changed | 1, nothing changed | PASS |
| TC-PR02 | `W("99999", 0)` | TX_BAD_AMOUNT (2), nothing changed | 2, nothing changed | PASS |
| TC-PR03 | `W("00002", 50001)` | TX_NOT_OWNER (6), nothing changed | 6, nothing changed | PASS |
| TC-PR04 | `W("00003", 50001)` | TX_DISABLED (8), nothing changed | 8, nothing changed | PASS |
| TC-PR05 | `W("00001", 50001)` | TX_LIMIT (9), nothing changed | 9, nothing changed | PASS |

## TC-H01 to TC-M02 — History record, full history, messages

- **Requirements:** FS-03, GR-06  **Level:** Integration  **Technique:** Output coverage
- **Objective:** check history record, full history, messages
- **Preconditions:** Ahmet standard session. 00001 Ahmet 1500.00 SP, 00002 Mehmet 300.00 NP, 00003 Ayse 50.00 SP disabled, 00004 Ahmet 5000.00 NP; reset per group

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-H01 | `T("00001", "00002", 100) == TX_OK && bank.history[0].command == CMD_TRANSFER && strcmp(bank.history[0].account_id, "00001") == 0 && strcmp(bank.history[0].target_id, "00002") == 0 && bank.history[0].amount == 100 && bank.history[0].owner[0] == '\0'` | 1 (1) | 1 | PASS |
| TC-H02 | `W("00001", 1)` | TX_HISTORY_FULL (12), nothing changed | 12, nothing changed | PASS |
| TC-M01 | `msg_ok` | 1 (1) | 1 | PASS |
| TC-M02 | `strcmp(tx_message((TxStatus)99), "Error: unknown status.")` | 0 (0) | 0 | PASS |

## TC-R01 — 1000 random monetary operations (seed 12345), invariants checked after each

- **Requirements:** GR-03, GR-04, GR-06  **Level:** Integration  **Technique:** Shotgun / random testing
- **Objective:** check 1000 random monetary operations (seed 12345), invariants checked after each
- **Preconditions:** Ahmet standard session. 00001 Ahmet 1500.00 SP, 00002 Mehmet 300.00 NP, 00003 Ayse 50.00 SP disabled, 00004 Ahmet 5000.00 NP; reset per group

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-R01 | `bad` | 0 (0) | 0 | PASS |

## TC-RG01 to TC-RG04 — Transaction count limit on monetary commands

- **Requirements:** FS-02, GR-06  **Level:** Integration  **Technique:** Regression, boundary values
- **Objective:** check transaction count limit on monetary commands
- **Preconditions:** Ahmet standard session. 00001 Ahmet 1500.00 SP, 00002 Mehmet 300.00 NP, 00003 Ayse 50.00 SP disabled, 00004 Ahmet 5000.00 NP; reset per group

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| TC-RG01 | `W("00001", 100)` | TX_COUNT_MAX (13), nothing changed | 13, nothing changed | PASS |
| TC-RG02 | `D("00001", 100)` | TX_COUNT_MAX (13), nothing changed | 13, nothing changed | PASS |
| TC-RG03 | `T("00001", "00002", 100)` | TX_COUNT_MAX (13), nothing changed | 13, nothing changed | PASS |
| TC-RG04 | `W("00001", 100)` | TX_OK (0) | 0 | PASS |

## RND-01 — 1000 random amount strings (seed 2026) compared with an independent checker

- **Requirements:** GR-02, GR-06  **Level:** Unit  **Technique:** Shotgun / random testing
- **Objective:** check 1000 random amount strings (seed 2026) compared with an independent checker
- **Preconditions:** None (pure function)

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| RND-01 | `1000 random amount strings` | 0 mismatches | 0 | PASS |

## WB-L01 to WB-L09 — session_login paths, conditions and loop counts

- **Requirements:** FR-01  **Level:** Unit  **Technique:** Basic path, condition and loop testing
- **Objective:** check session_login paths, conditions and loop counts
- **Preconditions:** Accounts built in memory

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| WB-L01 | `session_login(&s, &bank, 1, NULL)` | 0 (0) | 0 | PASS |
| WB-L02 | `session_login(&s, &bank, 1, NULL)` | 1 (1) | 1 | PASS |
| WB-L03 | `session_login(&s, &bank, 0, NULL)` | 0 (0) | 0 | PASS |
| WB-L04 | `session_login(&s, &bank, 0, "Ahmet")` | 0 (0) | 0 | PASS |
| WB-L05 | `session_login(&s, &bank, 0, "Ahmet")` | 1 (1) | 1 | PASS |
| WB-L06 | `session_login(&s, &bank, 0, "Mehmet")` | 1 (1) | 1 | PASS |
| WB-L07 | `session_login(&s, &bank, 0, "Nobody")` | 0 (0) | 0 | PASS |
| WB-L08 | `session_login(&s, &bank, 0, "Ahmet")` | 0 (0) | 0 | PASS |
| WB-L09 | `session_login(&s, &bank, 0, "Ahmet")` | 0 (0) | 0 | PASS |

## WB-F00 to WB-F03 — find_account loop

- **Requirements:** FR-07  **Level:** Unit  **Technique:** Loop testing
- **Objective:** check find_account loop
- **Preconditions:** 0 or 3 accounts in memory

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| WB-F00 | `find_account(&bank, "00001") == NULL` | 1 (1) | 1 | PASS |
| WB-F01 | `find_account(&bank, "00001") == &bank.accounts[0]` | 1 (1) | 1 | PASS |
| WB-F02 | `find_account(&bank, "00002") == &bank.accounts[1]` | 1 (1) | 1 | PASS |
| WB-F03 | `find_account(&bank, "00003") == &bank.accounts[2]` | 1 (1) | 1 | PASS |

## WB-W01 to WB-W12 — do_withdrawal paths

- **Requirements:** FR-02, GR-06  **Level:** Unit  **Technique:** Basic path testing
- **Objective:** check do_withdrawal paths
- **Preconditions:** Standard session for Ahmet

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| WB-W01 | `withdraw("00001", 100)` | TX_NOT_LOGGED_IN (1) | 1 | PASS |
| WB-W02 | `withdraw("00001", 0)` | TX_BAD_AMOUNT (2) | 2 | PASS |
| WB-W03 | `withdraw("00001", 100)` | TX_HISTORY_FULL (12) | 12 | PASS |
| WB-W04 | `withdraw("99999", 100)` | TX_NOT_FOUND (5) | 5 | PASS |
| WB-W05 | `withdraw("00002", 100)` | TX_NOT_OWNER (6) | 6 | PASS |
| WB-W06 | `withdraw("00001", 100)` | TX_NEW_ACCOUNT (7) | 7 | PASS |
| WB-W07 | `withdraw("00001", 100)` | TX_DISABLED (8) | 8 | PASS |
| WB-W08 | `withdraw("00001", 100)` | TX_COUNT_MAX (13) | 13 | PASS |
| WB-W09 | `withdraw("00001", LIMIT_WITHDRAWAL + 1)` | TX_LIMIT (9) | 9 | PASS |
| WB-W10 | `withdraw("00001", 100)` | TX_INSUFFICIENT (10) | 10 | PASS |
| WB-W11 | `withdraw("00001", 100)` | TX_OK (0) | 0 | PASS |
| WB-W12 | `s.withdrawn` | 100 (100) | 100 | PASS |

## WB-W13 to WB-W14 — over_limit: second condition skipped

- **Requirements:** GR-04  **Level:** Unit  **Technique:** Condition testing
- **Objective:** check over_limit: second condition skipped
- **Preconditions:** Administrator session

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| WB-W13 | `do_withdrawal(&bank, &s, "Ahmet", "00001", LIMIT_WITHDRAWAL + 1)` | TX_OK (0) | 0 | PASS |
| WB-W14 | `s.withdrawn` | 0 (0) | 0 | PASS |

## WB-C01 to WB-C04 — company_index loop

- **Requirements:** FR-04  **Level:** Unit  **Technique:** Loop testing
- **Objective:** check company_index loop
- **Preconditions:** Standard session for Ahmet

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| WB-C01 | `do_paybill(&bank, &s, NULL, "00001", "EC", 100)` | TX_OK (0) | 0 | PASS |
| WB-C02 | `do_paybill(&bank, &s, NULL, "00001", "CQ", 100)` | TX_OK (0) | 0 | PASS |
| WB-C03 | `do_paybill(&bank, &s, NULL, "00001", "FI", 100)` | TX_OK (0) | 0 | PASS |
| WB-C04 | `do_paybill(&bank, &s, NULL, "00001", "XX", 100)` | TX_BAD_COMPANY (3) | 3 | PASS |

## WB-U01 to WB-U04 — can_use_account guard

- **Requirements:** FR-01  **Level:** Unit  **Technique:** Condition testing
- **Objective:** check can_use_account guard
- **Preconditions:** Standard session for Ahmet

| ID | Input / call | Expected | Actual | Verdict |
|---|---|---|---|---|
| WB-U01 | `can_use_account(&s, &bank.accounts[0], NULL)` | 0 (0) | 0 | PASS |
| WB-U02 | `can_use_account(&s, NULL, NULL)` | 0 (0) | 0 | PASS |
| WB-U03 | `can_use_account(&s, &bank.accounts[0], NULL)` | 0 (0) | 0 | PASS |
| WB-U04 | `can_use_account(&s, &bank.accounts[0], NULL)` | 1 (1) | 1 | PASS |

## System tests

Technique: Scenario, output coverage. Each case is a folder `tests/system/<ID>/` with its start data (accounts.csv), typed input, expected console text and expected CSV files. The actual console text and CSV files are in `results/system/<ID>/`.

### ST-01 — Commands before login, failed logins, second login

- **Requirements:** FR-01, FR-10  **Level:** System
- **Objective:** Commands before login, failed logins, second login
- **Preconditions:** accounts.csv of this folder
- **Input:** `withdrawal / logout / login / root / login / standard / Nobody / login / standard / Ayse / deposit / login / admin / login / logout`
- **Expected:** Every command before login is rejected; only the admin login succeeds; files keep the same data; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-02 — Worked example of section 4.3

- **Requirements:** FR-02, FR-03, FR-04, GR-04, GR-05, FS-01, FS-02, FS-03  **Level:** System
- **Objective:** Worked example of section 4.3
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / standard / Ahmet / withdrawal / 00001 / 200 / withdrawal / 00001 / 300.01 / transfer / 00001 / 00002 / 100 / paybill / 00001 / EC / 50 / logout`
- **Expected:** 00001 ends with 1149.85 and count 3; three history rows; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-03 — Inclusive session limits shared by accounts with the same owner name

- **Requirements:** FR-05, GR-04, GR-05  **Level:** System
- **Objective:** Inclusive session limits shared by accounts with the same owner name
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / standard / Ali / withdrawal / 00001 / 300 / withdrawal / 00003 / 200 / withdrawal / 00001 / 0.01 / deposit / 00001 / 100 / transfer / 00001 / 00002 / 600 / transfer / 00003 / 00002 / 400 / transfer / 00001 / 00002 / 0.01 / paybill / 00001 / EC / 2000 / paybill / 00001 / EC / 0.01 / paybill / 00001 / CQ / 2000 / paybill / 00001 / FI / 2000 / paybill / 00003 / FI / 0.01 / logout`
- **Expected:** Each limit can be reached exactly; one kurus more is rejected; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-04 — Funds including the fee and the balance range

- **Requirements:** FR-02, FR-03, FR-05, GR-03, GR-05  **Level:** System
- **Objective:** Funds including the fee and the balance range
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / admin / withdrawal / 00001 / Ali / 500 / withdrawal / 00001 / Ali / 499.95 / deposit / 00002 / Veli / 0.06 / deposit / 00002 / Veli / 0.05 / transfer / 00001 / Ali / 00002 / 0.01 / deposit / 00001 / Ali / 10 / transfer / 00001 / Ali / 00002 / 1 / deposit / 00003 / Can / 0.09 / deposit / 00003 / Can / 0.10 / deposit / 00004 / Can / 0.05 / logout`
- **Expected:** No balance goes below 0.00 or above 99999.99 after fees; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-05 — Administrative commands and their rejections

- **Requirements:** FR-06, FR-07, FR-08, FR-09, GR-01, GR-06, FS-02, FS-03  **Level:** System
- **Objective:** Administrative commands and their rejections
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / admin / create / 00009 / Can / 250 / create / 00009 / Eda / 1 / withdrawal / 00009 / Can / 1 / delete / 00009 / Can / disable / 00002 / Wrong / disable / 00002 / Mehmet / disable / 00002 / Mehmet / changeplan / 00002 / Mehmet / changeplan / 00001 / Ahmet / changeplan / 00001 / Ahmet / delete / 00003 / Ayse / create / 00003 / Eda / 1 / delete / 00007 / Eda / create / 00000 / Eda / create / 00008 / a,b / 1 / create / 00008 / Eda / 100000 / create / 00008 / Eda / abc / delete / 00002 / Mehmet / logout`
- **Expected:** Only the accepted commands appear in the history; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-06 — Standard user permissions and account status

- **Requirements:** FR-01, FR-03, GR-03, GR-06  **Level:** System
- **Objective:** Standard user permissions and account status
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / standard / Ahmet / create / delete / disable / changeplan / withdrawal / 00002 / 1 / deposit / 00002 / 5 / withdrawal / 00004 / 1 / withdrawal / 00099 / 1 / transfer / 00001 / 00001 / 1 / transfer / 00001 / 00003 / 1 / transfer / 00001 / 00099 / 1 / logout`
- **Expected:** All twelve requests are rejected and nothing changes; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-07 — Malformed and unusual input

- **Requirements:** GR-01, GR-02, GR-06  **Level:** System
- **Objective:** Malformed and unusual input
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / standard / Ahmet / Deposit /  / <150 characters> / withdrawal / 12X45 / withdrawal / 00001 / abc / withdrawal / 00001 / -5 / deposit / 00001 / 5.123 / deposit / 00001 / 0 / paybill / 00001 / XX / 5 / transfer / 00001 / 1234 / deposit / 00001 / <150 characters> / logout`
- **Expected:** Each bad input is explained; no crash; nothing changes; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-08 — Input ends before logout

- **Requirements:** FR-10, FS-01, FS-03  **Level:** System
- **Objective:** Input ends before logout
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / admin / delete / 00002 / Mehmet`
- **Expected:** Changes are discarded and transactions.csv is not written; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-09 — accounts.csv is missing

- **Requirements:** FS-01  **Level:** System
- **Objective:** accounts.csv is missing
- **Preconditions:** no accounts.csv
- **Input:** `login / admin`
- **Expected:** Problem reported, no file created, exit code 1; exit code 1
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-10 — A record cannot be read

- **Requirements:** FS-01  **Level:** System
- **Objective:** A record cannot be read
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / admin`
- **Expected:** Line 3 reported, file unchanged; exit code 1
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-11 — Regression: invalid UTF-8 in accounts.csv

- **Requirements:** FS-01, GR-01  **Level:** System
- **Objective:** Regression: invalid UTF-8 in accounts.csv
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / admin`
- **Expected:** Line 2 reported, file unchanged; exit code 1
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-12 — Regression: invalid UTF-8 typed, Turkish name saved and reloaded

- **Requirements:** FR-06, GR-01, FS-01  **Level:** System
- **Objective:** Regression: invalid UTF-8 typed, Turkish name saved and reloaded
- **Preconditions:** accounts.csv of this folder
- **Input (run 1):** `login / admin / create / 00009 / Ay�e / 1 / create / 00010 / Ayşe Çelik / 5 / logout`
- **Input (run 2):** `login / standard / Ayşe Çelik / withdrawal / 00010 / 1 / logout`
- **Expected:** The Turkish name can log in again in a second run; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-13 — Regression: transaction count limit

- **Requirements:** FS-02, FS-01, GR-06  **Level:** System
- **Objective:** Regression: transaction count limit
- **Preconditions:** accounts.csv of this folder
- **Input (run 1):** `login / standard / Ali / withdrawal / 00001 / 1 / withdrawal / 00001 / 1 / logout`
- **Input (run 2):** `login / admin / disable / 00001 / Ali / logout`
- **Expected:** The count stops at 999999999 and the file can still be loaded; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-14 — Next session: new account usable, deleted number free, history replaced

- **Requirements:** FR-06, FR-07, FS-03  **Level:** System
- **Objective:** Next session: new account usable, deleted number free, history replaced
- **Preconditions:** accounts.csv of this folder
- **Input (run 1):** `login / admin / create / 00009 / Can / 20 / delete / 00002 / Mehmet / logout`
- **Input (run 2):** `login / standard / Can / withdrawal / 00009 / 10 / logout`
- **Input (run 3):** `login / admin / create / 00002 / Eda / 5 / logout`
- **Expected:** Only the last session is in transactions.csv; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-15 — Administrator: no session limits, fees charged, owner must match

- **Requirements:** FR-01, FR-03, FR-04, GR-04, GR-05  **Level:** System
- **Objective:** Administrator: no session limits, fees charged, owner must match
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / admin / withdrawal / 00001 / Ahmet / 600 / withdrawal / 00001 / Mehmet / 1 / deposit / 00002 / Mehmet / 1000 / transfer / 00002 / Mehmet / 00001 / 1200 / paybill / 00001 / Ahmet / FI / 2000.01 / logout`
- **Expected:** Amounts above the standard limits are accepted; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-16 — Fee uses the plan at the time of the command

- **Requirements:** FR-09, GR-05  **Level:** System
- **Objective:** Fee uses the plan at the time of the command
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / admin / changeplan / 00001 / Ahmet / withdrawal / 00001 / Ahmet / 100 / logout`
- **Expected:** 0.10 TL fee after the change to NP; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-17 — Input with Windows line endings (CR LF)

- **Requirements:** GR-02, GR-06  **Level:** System
- **Objective:** Input with Windows line endings (CR LF)
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / admin / deposit / 00001 / Ahmet / 1 / logout`
- **Expected:** Same result as with LF input; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-18 — An over-long line at each prompt cancels only that command

- **Requirements:** GR-06  **Level:** System
- **Objective:** An over-long line at each prompt cancels only that command
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / <150 characters> / login / standard / <150 characters> / login / admin / delete / <150 characters> / disable / 00001 / <150 characters> / create / 00009 / Can / <150 characters> / deposit / <150 characters> / deposit / 00001 / <150 characters> / transfer / 00001 / Ahmet / <150 characters> / paybill / 00001 / Ahmet / <150 characters> / logout`
- **Expected:** Every over-long line is reported; nothing changes; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-19 — The files cannot be saved at logout

- **Requirements:** FS-01, FS-03, FR-10  **Level:** System
- **Objective:** The files cannot be saved at logout
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / admin / delete / 00002 / Mehmet / logout`
- **Expected:** Problem reported, accounts.csv unchanged, exit code 1; exit code 1
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-20 — A typed line that contains a NUL byte is rejected

- **Requirements:** GR-06  **Level:** System
- **Objective:** A typed line that contains a NUL byte is rejected
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / stand<NUL>ard`
- **Expected:** The line is reported, no session starts, no file is changed; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-21 — The last input line has no line ending

- **Requirements:** FR-10, FS-01, GR-02  **Level:** System
- **Objective:** The last input line has no line ending
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / admin / logout`
- **Expected:** logout is still carried out and the files are saved; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-22 — Input ends right after a NUL byte

- **Requirements:** GR-06, FR-10  **Level:** System
- **Objective:** Input ends right after a NUL byte
- **Preconditions:** accounts.csv of this folder
- **Input:** `<NUL>`
- **Expected:** The line is reported as unreadable, then the session ends without changes; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### ST-23 — Very large deposits are rejected, not read as a smaller amount

- **Requirements:** FR-05, GR-02, GR-03, GR-06  **Level:** System
- **Objective:** Very large deposits are rejected, not read as a smaller amount
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / standard / Ali / deposit / 00001 / 999999999999 / deposit / 00001 / 500000 / deposit / 00001 / 100001 / deposit / 00001 / 100000.10 / deposit / 00001 / 100000.09 / logout`
- **Expected:** Only 100000.09 is accepted (100000.09 - 0.10 fee = 99999.99); exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

## Acceptance tests

Technique: User story acceptance. Each case is a folder `tests/acceptance/<ID>/` with its start data (accounts.csv), typed input, expected console text and expected CSV files. The actual console text and CSV files are in `results/acceptance/<ID>/`.

### AT-01 — Standard customer: as Ahmet I can deposit, pay a bill and send money, and see it saved

- **Requirements:** FR-01, FR-03, FR-04, FR-05, FR-10  **Level:** Acceptance
- **Objective:** Standard customer: as Ahmet I can deposit, pay a bill and send money, and see it saved
- **Preconditions:** accounts.csv of this folder
- **Input:** `login / standard / Ahmet / deposit / 00001 / 50 / paybill / 00001 / CQ / 120.50 / transfer / 00001 / 00002 / 250 / logout`
- **Expected:** Balances and history match what the customer did, fees included; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS

### AT-02 — Administrator: open, block, change and close accounts; the new customer can bank the next day

- **Requirements:** FR-01, FR-06, FR-07, FR-08, FR-09, FR-10  **Level:** Acceptance
- **Objective:** Administrator: open, block, change and close accounts; the new customer can bank the next day
- **Preconditions:** accounts.csv of this folder
- **Input (run 1):** `login / admin / create / 00100 / Zeynep Kaya / 1000 / disable / 00002 / Mehmet / changeplan / 00001 / Ahmet / delete / 00003 / Ayse / logout`
- **Input (run 2):** `login / standard / Mehmet / login / standard / Zeynep Kaya / withdrawal / 00100 / 100 / logout`
- **Expected:** The blocked customer cannot log in; the new one can; exit code 0
- **Actual:** Console and CSV files equal to the expected files
- **Verdict:** PASS
