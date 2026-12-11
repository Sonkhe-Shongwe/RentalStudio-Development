# Open issues

M0: RESOLVED by owner-local Git merge and verified remote file parity. Destination native CI run 48740332013 passed; logs verified.

R0: Full line-by-line code and asset/license review, compact screenshot review, direct runtime profiling and complete reachable-mode reconciliation remain pending.

Release: Existing upstream CI passed but clean offline Windows machine verification and published release are absent.

R0-02 completed; R0-03 investigates persistent ledger reopen limits, legacy source-adjacent storage, exact money/ID behavior, text validation and conditional launch modes. See CAPABILITY_REGISTER.md. These are source findings or hypotheses, not newly reproduced bugs.

R0-03 map completed: TD-01 through TD-12 in TECHNICAL_DEBT_REGISTER.md remain open. Prioritize write/reopen consistency, malformed data handling, migration preflight and exact cents. No new runtime reproductions. R0-04 next.
