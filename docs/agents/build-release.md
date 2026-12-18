# Build, CI and versions

Debian packages (`qico-common`, `qico`, `qico-qcc`; `qico` and `qico-qcc`
conflict, install one of them):

```sh
autoreconf -fi
dpkg-buildpackage -us -uc -b
```

CI (`.github/workflows/debian.yml`) builds them for Debian 13 (amd64 and
i386) on every push and PR. The package version is computed by
`debian/ci-version`:

- a tag `vX.Y.Z` builds `X.Y.Z-1`; `AC_INIT` in `configure.ac` must say
  `X.Y.Z` (CI fails otherwise);
- other commits build `X.Y.Z~gitN.SHA-1`, where `X.Y.Z` is the `AC_INIT`
  version and `N` the number of commits since the last tag. This sorts
  before the release `X.Y.Z-1`.

To release: raise `AC_INIT` (third number for fixes, second for features)
in a PR, merge, then tag `vX.Y.Z` on master. CI attaches the `.deb` files
to a GitHub release for the tag.
