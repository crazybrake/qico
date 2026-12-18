# Tests and the FTN lab

- Unit tests: `tests/` (cmake, cmocka):
  `cmake -B build -DWITH_TESTS=1 && cmake --build build && ctest --test-dir build`.
- Session tests run in the FTN lab on host `codex` (user `ftn`,
  `~/ftn-infra/lab`): a copy of node `2:5030/87` and point `2:5030/87.87`
  in Docker on an internal network, plus a copy of the node on the original
  i386 0.57.1xe packages (`docker compose --profile ref`).
  `./stress.sh [-z] [rounds] [limit] [node-container]` sends files both
  ways and reports hung sessions. Run it against both node copies for any
  change in `src/binkp.c`, `src/ls_zmodem.c`, `src/emsi.c` or the outbound
  code.
- qico rereads its config on `qctl -R` or SIGHUP; no restart needed.
