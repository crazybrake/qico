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

Other builds come from glasslike/qico:
`.github/workflows/compile-check.yml`, `debian-12.yml`, `debian-13.yml` and
`netbsd.yml` with their scripts in `.github/scripts/`, and `BUILD.md`. Do
not change them here; send changes to `glasslike/qico`.

Version (`debian/ci-version`, written into `debian/changelog` by CI):

`AC_INIT` comes from `glasslike/dev`, for example `0.60.6-dev`;
`ci-version` drops the `-dev`, so a build of master is `0.60.6~gitN.SHA-1`
and sorts before the release `0.60.6`.

| Commit | AC_INIT | Package version |
|---|---|---|
| tagged `vX.Y.Z` | `X.Y.Z` (else CI fails) | `X.Y.Z-1` |
| after tag `vX.Y.Z` | still `X.Y.Z` | `X.Y.Z+gitN.SHA-1` |
| after tag | raised to `X.Y.W` | `X.Y.W~gitN.SHA-1` |

`N` is the number of commits since the last tag. `+` sorts after the
release, `~` before the next one, so apt always upgrades correctly.

Release: the version and the release are made in `glasslike/qico`
(`Release X.Y.Z` commits on `dev`). After a release is in this master, tag
the merge commit `vX.Y.Z` (it must equal `AC_INIT`) and push the tag: the
CI makes a GitHub release with the `.deb` files. Tag `v0.59.1` marks the
upstream base of the old fork.
