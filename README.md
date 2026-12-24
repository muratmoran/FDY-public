# FDY — public research artifact

This is the public, source-only artifact for completed FDY research. It
contains the verifier source and curated experiment tables. The article, its
bibliography, draft figures, review material, raw logs, local build products,
private Git history, and unfinished NeSy work are intentionally excluded.

## Contents

- `Murphi3.1/` contains the FDY-derived verifier source, fuzzy core, and
  protocol models. No executable, object file, verifier binary, or generated
  model output is tracked.
- `artifact/` contains legacy reproduction scripts and curated result tables.
  Its environment record omits the host name and private commit reference.

## Build notes

The verifier is FDY software derived from Stanford Murphi 3.1. Build it with
`make` in `Murphi3.1/src`; the output is named `fdy-verify`. The historical
paper's exact build is not claimed to be reproducible from this public export.

## Licences and provenance

FDY-authored code and documentation are available under the MIT licence in
[`LICENSE`](LICENSE). Stanford-derived components remain subject to the
original Murphi licence in [`LICENSES/Stanford-Murphi-3.1.txt`](LICENSES/Stanford-Murphi-3.1.txt).
Generated parser sources retain their Bison notices. See
[`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md) for the path-level map.
