# Requirements Traceability Matrix

Every requirement is split into testable rules. A range such as `TC-W01–11` means all test IDs from the first to the last number.
Test records: [TEST_CASES.md](TEST_CASES.md). Logs: `results/logs/`.

**Rules exercised: 94 / 94. Rules with all tests passing: 94; with a failing test: 0.**


## FR-01 Login

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FR-01.1 | Standard login with the owner name of at least one active account | TC-L04, WB-L05, WB-L06, ST-06 | Pass |
| FR-01.2 | Unknown name, different case or only disabled accounts: login fails | TC-L01–03, WB-L07–08, ST-01 | Pass |
| FR-01.3 | Administrator logs in without a password | WB-L02, ST-05, ST-15 | Pass |
| FR-01.4 | accounts.csv is loaded at login | ST-02, ST-09, ST-10 | Pass |
| FR-01.5 | Every command before login is rejected, logout included | ST-01, TC-W11, WB-W01 | Pass |
| FR-01.6 | A failed first login leaves the user logged out | ST-01, TC-L03 | Pass |
| FR-01.7 | A second login is rejected and the session stays active | ST-01, TC-L05, WB-L01 | Pass |
| FR-01.8 | Accounts with the same owner name belong to one customer | TC-W03, ST-03 | Pass |
| FR-01.9 | A standard user operates only on own active accounts | TC-W08, TC-W09, TC-L06–07, ST-06 | Pass |
| FR-01.10 | Transfers may credit any other active account | TC-E03, ST-02 | Pass |
| FR-01.11 | Administrator monetary commands need the owner of the source account | TC-A01–05, ST-15 | Pass |
| FR-01.12 | Only the modes admin and standard are accepted | V70–V73, ST-01 | Pass |

## FR-02 Withdrawal

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FR-02.1 | Amount and fee are deducted | TC-E01, WB-W11, ST-02 | Pass |
| FR-02.2 | Rejected when funds do not cover amount and fee | TC-W05, WB-W10, ST-04 | Pass |
| FR-02.3 | Administrator can withdraw | TC-A01, ST-15 | Pass |

## FR-03 Transfer

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FR-03.1 | Source pays amount and fee, target receives the full amount | TC-E03, TC-T01, ST-02 | Pass |
| FR-03.2 | Source and target must be different | TC-T03, ST-06 | Pass |
| FR-03.3 | Target must exist, be active and not new | TC-T04–06, ST-06 | Pass |
| FR-03.4 | A rejected transfer changes neither account | TC-T07–08, ST-04 | Pass |

## FR-04 Bill payment

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FR-04.1 | Amount and fee are deducted | TC-E04, ST-02 | Pass |
| FR-04.2 | EC, CQ and FI are accepted | TC-P01, TC-P03–04, WB-C01–03, V80–V82 | Pass |
| FR-04.3 | Other company codes are rejected | TC-P05–06, WB-C04, V83–V85, ST-07 | Pass |

## FR-05 Deposit

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FR-05.1 | Amount is credited and the fee taken from the same account | TC-D01, TC-D05, ST-04 | Pass |

## FR-06 Create

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FR-06.1 | Administrator creates an active student (SP) account | TC-C02–03, ST-05, AT-02 | Pass |
| FR-06.2 | The account number must be unique | TC-C05, ST-05 | Pass |
| FR-06.3 | No further operation on the new account in the same session | TC-C04, TC-W10, TC-T06, ST-05 | Pass |
| FR-06.4 | The new account is usable in the next session | ST-14, AT-02 | Pass |
| FR-06.5 | Rejected in standard mode | TC-C01, TC-C23, ST-06 | Pass |

## FR-07 Delete

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FR-07.1 | Removes an active or disabled account regardless of balance | TC-DEL03–04, TC-DEL06, ST-05, AT-02 | Pass |
| FR-07.2 | The number is not reused in the same session | TC-DEL05, ST-05 | Pass |
| FR-07.3 | The number is free in the next session | ST-14 | Pass |
| FR-07.4 | Number and matching owner name are required | TC-DEL01–02, ST-05 | Pass |
| FR-07.5 | Rejected in standard mode | TC-C24, ST-06 | Pass |

## FR-08 Disable

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FR-08.1 | An active account becomes disabled | TC-S01–02, ST-05, AT-02 | Pass |
| FR-08.2 | Disabling a disabled account is rejected | TC-S03–04, ST-05 | Pass |
| FR-08.3 | A disabled account can still be deleted | TC-DEL06, ST-05 | Pass |
| FR-08.4 | Owner must match; rejected in standard mode | ST-05, ST-06 | Pass |

## FR-09 Change plan

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FR-09.1 | An active SP account changes to NP | TC-PL01–02, ST-05, ST-16 | Pass |
| FR-09.2 | A repeated change is rejected | TC-PL03, ST-05 | Pass |
| FR-09.3 | A disabled account cannot change plan | TC-PL04, ST-05 | Pass |
| FR-09.4 | Rejected in standard mode | TC-PL05, ST-06 | Pass |

## FR-10 Logout

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FR-10.1 | Both files are saved and the program ends | F40, F50, ST-02, ST-21 | Pass |
| FR-10.2 | Session counters are cleared | TC-L08 | Pass |
| FR-10.3 | Logout without login is rejected | TC-L09, ST-01 | Pass |
| FR-10.4 | Input that ends before logout: reported, changes discarded | ST-08, ST-20, ST-22 | Pass |
| FR-10.5 | A save that fails is reported | F60–F61, ST-19 | Pass |

## GR-01 Accounts

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| GR-01.1 | Exactly five digits from 00001 to 99999 | V01–V08, TC-ID01–06, ST-07 | Pass |
| GR-01.2 | Leading zeros are preserved | F41, ST-02 | Pass |
| GR-01.3 | Name of 1-20 characters with at least one non-space | V10–V14, TC-N01–05 | Pass |
| GR-01.4 | Internal spaces are allowed | V15, TC-N06, AT-02 | Pass |
| GR-01.5 | Commas, double quotes and line breaks are excluded | V16–V19, TC-N07–09, ST-05 | Pass |
| GR-01.6 | Names are compared exactly, case included | TC-DEL02, TC-L02, TC-A02 | Pass |
| GR-01.7 | Names are valid UTF-8; Turkish letters work | V20, V24–V29, V90–V95, TC-N10–13, F70–F74, ST-11, ST-12 | Pass |

## GR-02 Money

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| GR-02.1 | Digits with an optional point and one or two digits | V30–V34, V37–V43, TC-AMT01–12, RND-01, ST-07 | Pass |
| GR-02.2 | Values are stored as integer kurus | V31–V32, TC-AMT03–05 | Pass |
| GR-02.3 | Monetary commands need a positive amount | TC-W06, TC-D06, TC-T09, TC-P08, ST-07 | Pass |
| GR-02.4 | A very large amount is never accepted as a smaller one | V36, V96–V97, ST-23 | Pass |
| GR-02.5 | An initial balance may be zero | TC-C02 | Pass |

## GR-03 Balances

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| GR-03.1 | Only active accounts send or receive money | TC-W09, TC-T05, ST-06 | Pass |
| GR-03.2 | Deposits and incoming transfers are usable in the same session | ST-15 | Pass |
| GR-03.3 | Every balance stays within 0.00 and 99999.99 | TC-D02–03, TC-T07, TC-C06–08, F23, ST-04, ST-23 | Pass |

## GR-04 Session limits

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| GR-04.1 | Withdrawal limit 500.00, inclusive | TC-W01–02, ST-03 | Pass |
| GR-04.2 | Transfer limit 1000.00, inclusive | TC-T01–02, ST-03 | Pass |
| GR-04.3 | Bill limit 2000.00 per company, inclusive | TC-P01–04, ST-03 | Pass |
| GR-04.4 | Sum over all accounts of the customer, fees excluded | TC-W03, ST-03 | Pass |
| GR-04.5 | Totals reset at the next login | TC-L08 | Pass |
| GR-04.6 | Administrators are exempt | TC-A01, TC-A04–05, WB-W13–14, ST-15 | Pass |
| GR-04.7 | Deposits have no session limit | TC-D07 | Pass |

## GR-05 Fees

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| GR-05.1 | 0.05 for SP and 0.10 for NP | TC-F01–02, ST-02, ST-16 | Pass |
| GR-05.2 | Administrators pay the fee too | ST-15 | Pass |
| GR-05.3 | The plan at the time of the command is used | ST-16 | Pass |
| GR-05.4 | Other commands are free | ST-05 | Pass |
| GR-05.5 | Final balance is checked before either account changes | TC-W04–05, TC-T08, ST-04 | Pass |
| GR-05.6 | Deposit: balance checked after amount minus fee | TC-D02–05, ST-04 | Pass |

## GR-06 Rejection

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| GR-06.1 | The error is explained and another command is accepted | ST-06, ST-07 | Pass |
| GR-06.2 | A rejected request changes nothing and costs nothing | TC-W02–03, TC-W05–11, TC-T02–09, ST-06 | Pass |
| GR-06.3 | Unexpected input does not crash the program | ST-07, ST-18, ST-20, ST-22, RND-01, TC-R01 | Pass |
| GR-06.4 | Documented error priority | TC-PR01–05 | Pass |

## FS-01 accounts.csv

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FS-01.1 | Read at login | F06–F13, ST-02 | Pass |
| FS-01.2 | All remaining accounts written in ascending number order | F41, F51, ST-14 | Pass |
| FS-01.3 | Status written as A or D | F08, F41, AT-02 | Pass |
| FS-01.4 | Missing or unreadable: reported, program stops, files unchanged | F01–F03, F20–F39, ST-09–11 | Pass |
| FS-01.5 | One header row, one record per line, two decimals | F41, F53, ST-02 | Pass |

## FS-02 Transaction counts

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FS-02.1 | Each successful change counts once | TC-E05, TC-S02, F41 | Pass |
| FS-02.2 | A new account has count 1 | TC-C03 | Pass |
| FS-02.3 | A transfer increases both counts | TC-E05, ST-02 | Pass |
| FS-02.4 | Login, logout and rejected commands do not count | ST-01, ST-06, TC-S04 | Pass |
| FS-02.5 | The stored count never exceeds what can be read back | TC-RG01–04, TC-RG10–13, F80–F85, ST-13 | Pass |

## FS-03 transactions.csv

| Rule | Description | Test case IDs | Result |
|---|---|---|---|
| FS-03.1 | Accepted changes are written in order | F42, ST-02, ST-03 | Pass |
| FS-03.2 | The previous session history is replaced | ST-14 | Pass |
| FS-03.3 | Only the header when nothing changed | F53, ST-01, ST-06 | Pass |
| FS-03.4 | Login, logout and rejected requests are omitted | ST-01, ST-05, ST-06 | Pass |
| FS-03.5 | Each command fills its own fields | F42, F52, TC-H01, TC-C11 | Pass |
| FS-03.6 | account_id holds the initiating account | ST-02, TC-H01 | Pass |

## Gaps and limits

- No rule is without a test.
- "Account list is full" cannot happen through real input: only 99999 different account numbers exist and the list holds 100000. It is checked at module level only (TC-C20).
- A full session history (10000 changes) is checked at module level (TC-H02, TC-C21, TC-C22), not through the console.
- The program was also tested on a physical Windows computer on 28 December 2026. The Windows console code page failure branches are not tested (see the limitations in the final report).
