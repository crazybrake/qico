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

Every portable build, and Linux amd64, arm64 and i386 (64-bit `time_t`)
builds of the tarball, compile with
`-Wall -Wno-format-truncation -Wno-format-zero-length -Werror` (`WFLAGS` in
`portable.yml`): a new warning fails CI. Fix the warning, do not turn it
off. The printf-like functions (`write_log`, `DEBUG`, `sline`, `title`,
`msgs` and others) carry `QPRINTF` (`src/qprintf.h`), so their formats are
checked too: cast each argument to the type of its conversion (`%ld` with
`(long)`, `%lld` with `(long long)` for `time_t` on the wire), as `time_t`,
`size_t` and `dword` differ between amd64, i386 and macOS. Check i386 with:

```sh
docker run --rm --platform linux/386 -v "$PWD:/w" -w /w \
  i386/debian:trixie sh -c 'apt-get update -qq &&
  apt-get install -y -qq gcc make libncurses-dev >/dev/null &&
  tar xzf qico-*.tar.gz && cd qico-*/ &&
  ./configure CPPFLAGS="-D_TIME_BITS=64 -D_FILE_OFFSET_BITS=64" &&
  make CFLAGS="-O2 -Wall -Wno-format-truncation -Wno-format-zero-length -Werror"'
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
