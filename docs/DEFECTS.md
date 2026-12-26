# Defects Found and Fixed

Evidence of the failures on the program before the fixes: `results/regression/before_fix.txt`.

## D-01 Broken UTF-8 was accepted in owner names
- **Found by:** review of `is_valid_name` and the Windows console input.
- **Failure:** byte sequences that are not UTF-8 were accepted, both when typed and when read from
  accounts.csv. The CSV files must be UTF-8, so such a file is damaged.
- **Reproducing tests:** V25-V29, V90, V91, V95 (8 failures before the fix), ST-11 (the broken file was loaded).
  Related tests: V24, TC-N10..N13, F70-F74, ST-12.
- **Fix:** `validation.c`, new function `utf8_length` checks every byte sequence. `account.c` and `file_io.c`
  use the same function now.
- **Result after the fix:** all pass. Turkish letters are still accepted (V92, ST-12).

## D-02 A large transaction count produced a file that could not be loaded
- **Found by:** review of `parse_count` (accepts at most 9 digits) and the counter updates.
- **Failure:** one more transaction on an account with count 999999999 saved 1000000000; the next login
  stopped with "Cannot load accounts.csv (line 2)".
- **Reproducing test:** ST-13 (failed before the fix). Related tests: TC-RG01..04, TC-RG10..13, F80-F85.
- **Fix:** `MAX_TX_COUNT` in common.h; `account.c` and `transaction.c` now refuse a change that would pass it with
  "Transaction count limit reached."; `parse_count` in file_io.c accepts exactly the values 0 to 999999999.
- **Result after the fix:** all pass.

## D-03 A very long name could overflow the owner field (fixed in an earlier version)
- **Failure:** the character counter skipped UTF-8 continuation bytes, so "a" followed by many bytes 0x80
  passed the 20 character rule although it did not fit into the 81 byte field.
- **Reproducing test:** V22. **Fix:** names with `strlen >= NAME_LEN` are rejected.

## D-04 A very large deposit was accepted as a smaller amount
- **Found by:** external review of `parse_amount`, then reproduced through the console.
- **Failure:** every amount from 100001 TL was read as 100000.00 TL plus its decimals. Because the fee is taken
  from the deposit, 100000.00 TL fits into an empty account, so a deposit of 500000 was reported as successful,
  99999.90 TL was credited and 100000.00 was written to transactions.csv. The old test V36 expected the
  shortened value, so the tests did not find it.
- **Reproducing tests:** V36 (corrected), V96, V97, ST-23 (all four failed before the fix).
- **Fix:** the limit used to avoid overflow is now `AMOUNT_CAP_LIRA` (1,000,000 TL) in common.h, far above the
  largest amount that can be accepted (100,000.09 TL).
- **Result after the fix:** all pass. 4000 random console sessions (24000 monetary commands) compared with a
  separate model of the rules showed no difference; before the fix 130 sessions differed.
