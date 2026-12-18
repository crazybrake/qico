# Known problems

Problems found in qico. Move an entry to "Fixed" with its PR when the PR is
merged.

## Open

- Files of 2 GiB and more: sizes and offsets go through `long` and `(int)`
  casts in `src/binkp.c` (`store_data()`, `file_parse()`), and `%lu` of
  `long` in M_FILE/M_GET/M_GOT. Breaks on i386 and on `int`.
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
- Queue manager SIGSEGV on f87 about every 10 days: use-after-free when a
  dead line was the list tail (PR #10).
- `loglevels` empty or with empty items read past the string (PR #12); qcc
  left the terminal in the German NRC set (PR #13).
- binkp inactivity timeout fixed at 300 s: `bptimeout` (PR #15); client
  port open to the world: `serveraddr` (PR #16).
- "4095M received" in `total:` lines after a resumed file: the line used
  `toff - soff` (start of the last file) instead of `toff - stot`.
