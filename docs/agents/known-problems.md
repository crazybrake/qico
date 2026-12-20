# Known problems

Problems found in qico. Move an entry to "Fixed" with its PR when the PR is
merged.

## Open

- Files of 2 GiB and more are refused (PR #18: not sent, kept in the
  outbound; M_SKIP on receive). Sending them needs 64-bit sizes and offsets
  in `sendf`/`recvf` (`src/qcconst.h`), every protocol and the qcc IPC
  (`FETCH32`).
- binkp without NR: an `M_GET` that comes after a small file is sent to the
  end ("got M_GET for unknown file") was ignored, so the session hung until
  the timeout, each time again; seen with binkd 1.1a-115 links that keep a
  partial file. Fix in PR #34.
- qcc hangup (`h`) does not end a binkp or other IP session: qcc sends
  `QR_HANGUP` only to the session over UDP, and the session reads it at the
  top of its loop, while it waits in `select()` on the link socket for up
  to `bptimeout`.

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
- Allocation failures: `xmalloc()`, `xcalloc()` and `xrealloc()` log "could
  not allocate" and abort; the message printed `size_t` with `%d`. On f87
  the inbound qico ran under `softlimit -m 3000000` (3 MB), too little for
  sessions with long file lists and even for the log line; the node now
  uses 30 MB.
