# qico: notes for agents

Fork `crazybrake/qico` of `askovpen/qico` (continuation of qico
0.57.1xe/0.59.1), maintained for Fidonet node `2:5030/87` and its test
point `2:5030/87.87`. `CLAUDE.md` only includes this file.

Read only the topic file you need:

| Topic | File | Read when |
|---|---|---|
| Build, CI, versions, releases | `docs/agents/build-release.md` | building packages, touching `debian/`, `configure.ac`, `.github/` |
| Tests and the FTN lab on codex | `docs/agents/testing.md` | changing protocol, outbound or session code; testing a fix |
| Known problems | `docs/agents/known-problems.md` | starting on a bug; after fixing one (update it) |
| Point container (Docker) | `docs/agents/point-container.md` | touching `Dockerfile`, `compose.yaml`, `docker/` |

Source map (`src/`): `binkp.c` binkp; `emsi.c`, `hydra.c`, `janus.c`,
`ls_z*.c` other protocols; `session.c`, `protfm.c` session and file
handling; `outbound.c`, `queue.c` outbound and queue; `nodelist.c` nodelist
index; `daemon.c` queue manager; `qipc*.c`, `clserv.c` control channel;
`qctl.c`, `qcc.c` control tools; `config.c`, `qconf.c`, `flag*.c` config.

## Rules

- Work on a branch, open a pull request against `crazybrake/qico` master.
  Never push to master directly, never open PRs against `askovpen/qico`
  unless the owner asks.
- Base every PR on master, not on another PR's branch: GitHub does not
  retarget stacked PRs, they get merged into the wrong branch. If a change
  needs an open PR, wait until it is merged.
- One problem per branch and PR. Explain in the commit message what was
  broken, how it showed, and how the fix was tested.
- Never commit secrets: `f87-passwd`, `state/`, real session or areafix
  passwords, private keys. Check `git diff --cached` before each commit.
- The live node `2:5030/87` (host `nvm2.spb.ru`) is production. Do not call
  it, change anything on it, or run node tools there without an explicit OK
  from the owner for that action. Point `2:5030/87.87` is the owner's test
  point: it may be used for experiments.
- Keep on-disk and on-wire formats compatible with 0.57.1xe on i386
  (outbound, flags, `qstoutbound`, nodelist index is rebuilt and may
  differ). Older peers must keep working.
- Format Markdown with `rumdl` at line length 75 (see `.rumdl.toml`); do
  not break inline code spans.
