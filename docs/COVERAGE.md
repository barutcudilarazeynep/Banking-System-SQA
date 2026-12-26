# Coverage

Measured with `bash tools/coverage.sh` (GCC `--coverage` and gcov) over all module, white box, system and
acceptance tests. Full listings: `results/coverage/*.gcov`; totals: `results/coverage/summary.txt`.

## Statement and decision coverage

| File | Functions | Statements (executable lines) | Branches taken at least once |
|---|---|---|---|
| account.c | find_account, was_deleted, add_record, create_account, check_admin_account, delete_account, disable_account, change_plan | 95 / 95 (100%) | 58 / 58 (100%) |
| session.c | is_usable_account, is_account_owner, session_login, session_logout, can_use_account | 32 / 32 (100%) | 30 / 30 (100%) |
| transaction.c | calculate_fee, tx_message, check_usable, check_initiator, over_limit, record, check_request, do_withdrawal, do_deposit, do_transfer, company_index, do_paybill | 118 / 118 (100%) | 93 / 93 (100%) |
| validation.c | is_valid_account_id, utf8_length, is_valid_name, parse_amount, parse_command, is_valid_role, is_valid_company | 85 / 85 (100%) | 90 / 90 (100%) |
| file_io.c | loading and saving of both files | 169 / 180 (93.89%) | 172 / 186 (92.47%) |
| main.c | console loop and command handling | 131 / 132 (99.24%) | 95 / 96 (98.96%) |

**Method.** Statement coverage is estimated with gcov line coverage; the code has one statement per line except
a few short `if (...) x = y;` lines, whose two outcomes are also counted as branches. gcov counts a branch for
every outcome of every atomic condition and every switch case, which is stricter than decision coverage.

## Statements that never ran

| File | Lines | Code | Reason |
|---|---|---|---|
| file_io.c | 134 | more records than MAX_ACCOUNTS | **Infeasible:** only 99999 different IDs exist and duplicates are rejected earlier. |
| file_io.c | 277-279 | remove temporary files after a failed write | Feasible only if writing fails (for example a full disk). Not tested. |
| file_io.c | 290-292, 295-298 | restore old files after a failed rename | Needs the file system to fail between two steps. Not tested. |
| main.c | 83 | console text could not be converted to UTF-8 | Windows console only; typed input cannot be simulated by the automated tests. Not tested. |

## Branch outcomes not taken

| File and line | Condition | Reason |
|---|---|---|
| file_io.c 133 | account list full | infeasible (see above) |
| file_io.c 202 | `fclose` or `ferror` reports failure | needs a write error; not tested |
| file_io.c 210 | NULL argument of the internal function make_name | infeasible: all callers pass valid pointers (defensive code) |
| file_io.c 212 | snprintf returns a negative number | infeasible in practice (defensive code) |
| file_io.c 230, 276, 289, 294 | failure handling after a failed write or rename | not tested (see above) |
| file_io.c 249 | history path too long for ".tmp" | executed by F111; the compiler merges this jump with another one, so gcov still shows 0 |
| file_io.c 250 | accounts path too long for ".bak" | infeasible: ".bak" and ".tmp" have the same length, so line 248 fails first |
| main.c 82 | UTF-8 conversion failed | Windows console only (see above) |

## Other white box measures
Basic block, condition, loop, path and data flow analyses with their tests are in [WHITE_BOX.md](WHITE_BOX.md).
