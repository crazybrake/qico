# Build, CI and versions

Debian packages: `qico-common`, `qico` and `qico-qcc`. `qico` and
`qico-qcc` conflict; install one (`qico-qcc` adds the `qcc` UI).

```sh
autoreconf -fi
dpkg-buildpackage -us -uc -b
```

CI: `.github/workflows/debian.yml` builds them in `debian:trixie` (amd64)
on every push and PR and uploads them as artifacts. A tag `vX.Y.Z` also
creates a GitHub release with the `.deb` files.

Portable builds: `.github/workflows/portable.yml` makes the source tarball
on Linux (`autoreconf -fi`, `./configure`, `make distcheck`) and builds
qico, qctl and qcc from that tarball on macOS (arm64 and x86_64), FreeBSD,
NetBSD and OpenBSD (VMs of `vmactions`, with `gmake`). The tarball has
`configure` and the generated parsers, so these systems need only a C
compiler, make and curses:

```sh
./configure && make
```

Version (`debian/ci-version`, written into `debian/changelog` by CI):

| Commit | AC_INIT | Package version |
|---|---|---|
| tagged `vX.Y.Z` | `X.Y.Z` (else CI fails) | `X.Y.Z-1` |
| after tag `vX.Y.Z` | still `X.Y.Z` | `X.Y.Z+gitN.SHA-1` |
| after tag | raised to `X.Y.W` | `X.Y.W~gitN.SHA-1` |

`N` is the number of commits since the last tag. `+` sorts after the
release, `~` before the next one, so apt always upgrades correctly.

Release: raise `AC_INIT` in `configure.ac` in a PR (third number for fixes,
second for features), merge, tag `vX.Y.Z` on master, push the tag. Tag
`v0.59.1` marks the upstream base of the fork.
