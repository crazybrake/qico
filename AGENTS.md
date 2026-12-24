# qico: notes for agents

`crazybrake/qico` is the packaging and lab branch of qico for Fidonet node
`2:5030/87`. The code is `glasslike/qico` `dev`, the common qico branch
since 2026-12-20: master is `glasslike/dev` plus `debian/`, the Debian CI
workflow, `tests/lab`, the point container and these notes. `CLAUDE.md`
only includes this file.

Read only the topic file you need:

| Topic | File | Read when |
|---|---|---|
| Build, CI, versions, releases | `docs/agents/build-release.md` | building packages, touching `debian/`, `configure.ac`, `.github/` |
| Tests and the FTN lab | `docs/agents/testing.md` | changing protocol, outbound or session code; testing a fix |
| Known problems | `docs/agents/known-problems.md` | starting on a bug; after fixing one (update it) |
| Point container (Docker) | `docs/agents/point-container.md` | touching `Dockerfile`, `compose.yaml`, `docker/` |

Source map (`src/`): `binkp.c` binkp; `emsi.c`, `hydra.c`, `janus.c`,
`ls_z*.c` other protocols; `session.c`, `protfm.c` session and file
handling; `outbound.c`, `queue.c` outbound and queue; `nodelist.c` nodelist
index; `daemon.c` queue manager; `qipc*.c`, `clserv.c` control channel;
`qctl.c`, `qcc.c` control tools; `config.c`, `qconf.c`, `flag*.c` config.

## Rules

- Code changes go to `glasslike/qico`: a topic branch from the current
  `glasslike/dev`, a pull request to `dev`, only when the owner says so.
  Never push to `dev` or `master` there, never merge. One problem per
  branch and PR; explain in the commit message what was broken, how it
  showed, and how the fix was tested. Never open PRs against
  `askovpen/qico`.
- Base every PR on `glasslike/dev`, not on another PR's branch or on this
  master: GitHub does not retarget stacked PRs. If a change needs an open
  PR, wait until it is merged.
- This master: changes of the packaging, the lab and these notes, on a
  branch, PR against `crazybrake/qico` master; the owner merges. Bring in
  `glasslike/dev` with a merge (never a rebase: master is public). Do not
  change code here: a code change that the node needs before glasslike
  merges it is a PR there first.
- Never commit secrets: `f87-passwd`, `state/`, real session or areafix
  passwords, private keys. Check `git diff --cached` before each commit.
- The live node `2:5030/87` (`nvm2.spb.ru`, in Docker) is production. Do
  not call it, change anything on it, or run node tools there without an
  explicit OK from the owner for that action. Point `2:5030/87.87` is the
  owner's test point: it may be used for experiments.
- Public texts (PRs, issues, comments, commit messages) say "in a lab" or
  "in Docker" and never name local machines or LAN addresses.
- Keep on-disk and on-wire formats compatible with 0.57.1xe on i386
  (outbound, flags, `qstoutbound`, nodelist index is rebuilt and may
  differ). Older peers must keep working.
- Format Markdown with `rumdl` at line length 75 (see `.rumdl.toml`); do
  not break inline code spans.
