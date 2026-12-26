# Controlled Requirement Change (CR-01)

**Request:** the session withdrawal limit of standard users changes from 500.00 TL to 750.00 TL.
**Done in:** a temporary copy made by `bash tools/change_request.sh`. The submitted sources keep 500.00 TL.

| Step | Action | Result |
|---|---|---|
| 1 | Change one line in common.h: `LIMIT_WITHDRAWAL 50000L` to `75000L` | code_change.diff |
| 2 | Run the unchanged test suite on the changed program | 350 passed, 7 failed |
| 3 | Update only the tests that depend on the limit | test_change.diff |
| 4 | Run the updated suite on the changed program | 357 passed, 0 failed |
| 5 | Run the original suite on the original program | 357 passed, 0 failed |

Tests that failed in step 2 and why they were updated:

| Test | Reason |
|---|---|
| TC-E02, ST-02 | 200.00 + 300.01 no longer passes the limit; the second amount became 550.01 |
| TC-E05 | checks the state after TC-E02 |
| TC-W02, TC-W03 | rely on TC-W01 reaching the limit exactly; TC-W01, W04 and W05 now use 750.00 |
| TC-PR05 | the amount above the limit became 750.01 |
| ST-03 | the second withdrawal that reaches the limit exactly became 450.00, so account 00003 ends at 149.80 |

All other tests (transfer, bill payment, administrator and file tests) stayed unchanged and passed.
Outputs: `results/change_request/`.
