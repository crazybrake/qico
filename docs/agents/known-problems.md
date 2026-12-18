# Known problems

Open bugs found in this fork. Remove an entry when its fix is merged; link
the PR.

- binkp/1.1 multi-batch: when both sides are qico and a batch had three or
  more messages, both start the next batch and wait for the other's EOB
  until the 300 s `BP_TIMEOUT` (`binkpsession()` in `src/binkp.c`).
- binkp: a zero-length file is never closed after sending, so the session
  never reaches EOB.
