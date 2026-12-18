# Known problems

Problems found in qico. Move an entry to "Fixed" with its PR when the PR is
merged.

## Open

- Queue manager crashes with SIGSEGV on f87 (0.57.1xe, i386): about every
  10 days, last 2026-12-18 16:22 MSK; runit restarts it. Core in the backup
  on bb (`pool/backup/ftn`, `var/ftn/core`). Not analysed.
- Files of 2 GiB and more: sizes and offsets go through `long` and `(int)`
  casts in `src/binkp.c` (`store_data()`, `file_parse()`), and `%lu` of
  `long` in M_FILE/M_GET/M_GOT. Breaks on i386 and on `int`.
- "4095M received" in `total:` lines of sessions that received nothing: a
  counter is -1 cast to unsigned. Cosmetic, but hides real numbers.
- f87 ran inbound qico under `softlimit -m 3000000` (3 MB): sessions with
  long file lists failed after a few KB. Raised to 30 MB on 2026-12-18.
  qico should log allocation failures instead of hanging.

## Fixed (in master since 2026-12-18)

- binkp/1.1 multi-batch: both qico sides waited for each other's EOB of the
  next batch until `BP_TIMEOUT` (PR #5).
- Zero-sized `.bsy`/`.csy` (written by tossers) locked a link forever:
  `killoldbsy` (PR #6).
- binkp: a zero-length file was never completed by the receiver, so the
  session hung (PR #7).
