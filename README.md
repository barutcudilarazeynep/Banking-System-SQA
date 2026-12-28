# Banking System — Software Quality Assurance Course Project

A command line banking simulator in C. One run is one session. Data is kept in two UTF-8 CSV files.

## Requirements
- gcc with `-std=gnu11` (MinGW on Windows)
- bash (Git Bash on Windows) for the test and tool scripts
- gcov, only for `tools/coverage.sh`
- no external libraries and no database

## Build and run (Git Bash on Windows, or Linux)
```bash
gcc -std=gnu11 -Wall -Wextra -Isrc src/*.c -o bank.exe
./bank.exe
```
`accounts.csv` must be in the folder the program is started from. **Logout rewrites `accounts.csv` and
`transactions.csv`**, so keep a copy of your sample data.

On Windows, type Turkish letters in a normal console (cmd, PowerShell, VS Code terminal); the program converts
the console code page to UTF-8.

## Tests
```bash
bash run_all_tests.sh               # everything: module, white box, system, acceptance
bash run_all_tests.sh --unit-only   # module and random tests only
bash tools/coverage.sh              # statement and decision coverage (needs gcov)
bash tools/run_mutants.sh           # 9 mutants, initial and final score
bash tools/change_request.sh        # controlled requirement change in a temporary copy
```
`run_all_tests.sh` builds the programs, gives every test its own empty folder with fresh data, compares the
console text and the CSV files with the expected ones and writes `results/`. Exit code 0 means everything
passed.

## Console conventions
- One value per line. After `Command: ` type a command in lower case.
- Each value is asked with a prompt; the answer is taken exactly as typed (no trimming).
- A line that is too long (more than 127 characters) or contains a NUL byte cancels the current command:
  `Invalid input: line too long or unreadable.`
- If input ends before logout: `Session incomplete. Changes discarded.` and nothing is written.
- Amounts: digits, optionally a point and one or two digits (`5`, `5.5`, `5.05`). No sign, no comma.
- Account ID: exactly five digits, 00001 to 99999. Owner: 1 to 20 characters, not only spaces, no comma,
  double quote or line break; capital and small letters are different.
- Exit code: 0 after logout or incomplete input, 1 if a file cannot be loaded or saved.

## Commands and prompt order
| Command | Who | Prompts, in order |
|---|---|---|
| login | anyone | `Mode (admin/standard): `, then for standard `Owner: ` |
| logout | logged in | none; saves and ends the program |
| withdrawal | both | Account ID, (admin: Owner), Amount (TL) |
| deposit | both | Account ID, (admin: Owner), Amount (TL) |
| transfer | both | Account ID, (admin: Owner), Target account ID, Amount (TL) |
| paybill | both | Account ID, (admin: Owner), Company code (EC/CQ/FI), Amount (TL) |
| create | admin | Account ID, Owner, Initial balance (TL) |
| delete, disable, changeplan | admin | Account ID, Owner |

Rules: standard limits per session are 500.00 (withdrawal), 1000.00 (transfer) and 2000.00 per company
(bills), inclusive, fees not counted. Fee: 0.05 for SP, 0.10 for NP. Balances stay between 0.00 and 99999.99.

## Messages

Success: `Login successful.` `Logout successful.` `Transaction successful.` (monetary commands)
`Operation successful.` (administrative commands).

Session and input: `Login required.` `Already logged in.` `Invalid mode.` `Login failed.` `Invalid command.`
`Admin permission required.` `Invalid account ID.` `Invalid amount.`

Files: `Cannot load accounts.csv (line N). Program stopped.` (line 0: file missing) `Could not save the files.`

Administrative errors: `Invalid owner name.` `Invalid balance.` `Account number already used.`
`Account list is full.` `Session history is full.` `Account not found.` `Owner does not match.`
`Account created in this session.` `Account is disabled.` `Invalid plan change.`
`Transaction count limit reached.`

Monetary errors (start with `Error: `): `amount must be positive.` `unknown company code.`
`accounts must be different.` `account not found.` `owner does not match account.`
`account is usable next session.` `account is disabled.` `session limit exceeded.` `insufficient funds.`
`maximum balance exceeded.` `session history is full.` `transaction count limit reached.`

## Error priority
The first failing check, from left to right, gives the message.

1. Before login every command except `login` answers `Login required.`
2. **login:** already logged in → mode → (owner prompt) → accounts.csv can be loaded → owner has an active
   account.
3. **Administrative commands:** admin permission (no prompts if missing) → account ID format → then
   - create: amount format → owner name → balance range → number already used → list full → history full
   - delete: account exists → owner matches → not created in this session → history full
   - disable: as delete → account active → count limit
   - changeplan: as delete → account active → plan is SP → count limit
4. **Monetary commands:** account ID format → (target ID format) → amount format → amount positive → history
   full → (transfer: different accounts) → (paybill: company code) → source account exists → owner → new
   account → disabled → count limit → (transfer: target exists → new → disabled → count limit) → session
   limit → funds including fee → maximum balance.

A rejected command changes nothing and costs no fee.

## Files
`accounts.csv`: header `account_id,owner,status,balance,plan,transaction_count`; status `A`/`D`; balance with
two decimals; plan `SP`/`NP`; count 0 to 999999999. Written in ascending account number order.

`transactions.csv`: header `command,account_id,target_id,owner,amount,company`; accepted changes of the last
session in order.

## Folder layout
| Folder | Content |
|---|---|
| src/ | program source |
| tests/unit/ | module, random and white box tests |
| tests/system/, tests/acceptance/ | console cases with start data and expected output |
| tools/ | case runner, coverage, mutation and change request scripts |
| results/ | logs, actual outputs, coverage, mutation, change request, regression evidence |
| docs/ | test plan, traceability, test records, analyses, final report |
| team/ | task board, pair programming, code review, contributions, commit history |

## Module owners
| Member | Source | Tests |
|---|---|---|
| Berra | common.h, main.c, account, session | test_account.c, system and acceptance cases |
| Buse | transaction | test_transaction.c |
| Dilara | validation, file_io | test_validation.c, test_file_io.c, test_random.c |
