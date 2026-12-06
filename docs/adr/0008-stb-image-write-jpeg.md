# 0008 — Use stb_image_write to Save Images as JPEG

## Status

Proposed

## Context

The client now wants the rendered image saved as a JPEG. JPEG is lossy, but
much smaller than PNG and opened by every viewer. Encoding it by hand (colour
conversion, discrete cosine transform, Huffman coding) is out of scope.

PNG stays as it is: `PngSaver` and LodePNG ([ADR 0005](0005-lodepng.md)) keep
working, and LodePNG cannot write JPEG.

Alternatives considered:

- **stb_image_write** — already considered for PNG in ADR 0005. One public
  domain header that also writes JPEG, with a one-call API. Its companion,
  `stb_image.h`, decodes JPEG, so tests can read a saved file back.
- **libjpeg-turbo** — the reference, fastest implementation, but a system
  library with a verbose C API and per-platform installation, like libpng.
- **TooJpeg** — a small single-file C++ encoder, but it writes through a
  byte-by-byte callback and has no decoder for the tests.
- **Write JPEG by hand** — far too much work for the course, and easy to get
  wrong.

## Decision

Use [stb_image_write](https://github.com/nothings/stb) (v1.19), fetched with
CMake `FetchContent` like LodePNG, and pinned to a commit because stb has no
release tags. The headers are added to the include path of both targets; the
implementation is compiled once, in `src/io/jpeg_saver.cpp`.

`JpegSaver` (in `src/io/`) implements `ImageSaver`, like `PngSaver`, so the
rest of the raytracer does not change. Tests use `stb_image.h` from the same
commit to read saved files back.

## Consequences

**Positive:**
- A new format is a new class behind the existing `ImageSaver` interface.
- Header-only and dependency-free: builds the same in the dev container and CI.
- The same commit gives both the writer (production) and the reader (tests).

**Negative:**
- JPEG is lossy: saved colours differ slightly from the rendered ones, so
  tests compare pixels with a tolerance.
- Pinned to a commit rather than a release: updating means choosing a new
  commit hash by hand.
- `FetchContent` downloads the whole stb repository on first configure, for
  two headers.
- The colour conversion from [0, 1] to [0, 255] is now written twice, once in
  each saver. It stays duplicated rather than changing `PngSaver`, which
  already worked.
