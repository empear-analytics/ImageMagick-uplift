# MSVC checks for campaign B's Windows-only branches

Owner's ruling, 2026-12-03 (`AGENTS.md`): code in campaign B's files that only Windows
compiles (`MAGICKCORE_WINDOWS_SUPPORT`, `_WIN32`, `_MSC_VER`, ...) may change by a
catalogue recipe, proven by an MSVC build of base and candidate and an object comparison.
The Mac session (campaign B) writes the steps; the Windows machine checks them. This file
is the contract between the two sessions.

## Who does what

- **Mac session (B)** commits each Windows-branch step on `campaign/M147-win`, one recipe
  per commit, with the usual `Recipe:` trailer, `Verified: guard` (the hook accepts only `oracle` or
  `guard`) and a body line `MSVC CHECK PENDING`. It pushes the
  branch and appends a line per commit to the queue below.
- **Windows session** pulls `campaign/M147-win`, checks every queued commit as described
  below, and pushes its verdicts back in this file's *Results* table (a docs-only commit on
  the same branch). It does not change source files. A step that fails is reported, not
  fixed.
- The Mac session then names each passed commit's MSVC result in the PR (and in a
  follow-up note commit), drops failed steps, and merges the branch into `campaign/M147`.

## The check, per commit `C`

Configuration: the Windows CI job (`.github/workflows/main.yml`, `build_windows`):
`Configure.Release.x64.exe /noWizard /VS2026 /x64 /static`, Release, x64, the
`windows-x64-static-openMP` dependencies. Build that configuration once; then for each
commit only the changed MagickCore files need recompiling.

1. Compile each `.c` file the commit changes (and each `.c` that includes a changed
   header) at `C^` (base) and at `C` (candidate), with exactly the compiler flags the
   solution uses for that file.
2. **Warnings**: the candidate must add no warning over the base for that file (the CI
   level, plus `/W4` as a stricter look; report any new `/W4` warning even if CI would
   pass).
3. **Objects**: compare `dumpbin /disasm /relocations` of the two `.obj` files, after
   removing what is expected to differ: `__LINE__` immediates, `__FILE__`/string-pool
   symbol names, section/COMDAT ordering, timestamps. Report one of
   - `IDENTICAL` (byte or normalised-disassembly identical),
   - `MODULO-IDENTICAL` (same instructions per function once functions are matched by
     name; a moved static helper may be inlined or emitted separately: say which),
   - `DIFFERENT`, with the differing functions and a short excerpt.
4. Repeat 1-3 for `x86` if the commit touches code under `_WIN64`/pointer-size
   conditionals; otherwise x64 alone is enough.
5. **Compiled arm**: an object comparison proves something only when the arm the
   commit touches is compiled in this configuration. Say, per commit, whether it is (the
   candidate object holds the new helper's symbol or the moved code; `dumpbin /symbols`,
   or a planted `#error` in the arm). An arm the configuration leaves out (for example
   `MAGICKCORE_MODULES_SUPPORT` or `MAGICKCORE_INSTALLED_SUPPORT` code in a `/static`
   build, `_MAGICKDLL_` code) is reported `NOT COMPILED`, which is not a pass; name the
   configuration that would compile it if you know one.

Write the comparison as a reusable script, `tools/win/msvc_obj_compare.ps1` (or `.cmd`),
taking the commit and the file list, and commit it with your first results; first prove it
on a commit that changes only a comment (expect `IDENTICAL`) and on one that changes a
literal (expect `DIFFERENT`).

## Questions for the Windows session (Mac asks; answer in a Results note)

- Which of these does the `/static` x64 configuration define in its
  `magick-baseconfig.h` (or the project's preprocessor definitions)?
  `MAGICKCORE_INSTALLED_SUPPORT`, `MAGICKCORE_WINGDI32_DELEGATE`,
  `MAGICKCORE_EXCLUDE_DEPRECATED`, `MAGICKCORE_CONFIGURE_PATH`,
  `MAGICKCORE_SHARE_PATH`, `_MAGICKDLL_`, `_DLL`, `_LIB`. The answer decides whether
  `configure-paths.c`'s registry arm (`MAGICKCORE_WINDOWS_SUPPORT &&
  !(MAGICKCORE_CONFIGURE_PATH || MAGICKCORE_SHARE_PATH)` under
  `MAGICKCORE_INSTALLED_SUPPORT`) and `deprecate.c`'s GDI functions are compiled in CI.

## Queue (Mac appends)

| Commit | File(s) | Recipe | Windows-only code touched |
|---|---|---|---|
| `5fd4dc808` | `MagickCore/configure-paths.c` | E (x2) | `MAGICKCORE_WINDOWS_SUPPORT` (DLL and PerlMagick module paths), `MAGICKCORE_WINDOWS_SUPPORT \|\| __MINGW32__` (home fallback) |
| `0701302fd` | `MagickCore/deprecate.c` | P | `MAGICKCORE_WINGDI32_DELEGATE` (`CropImageToHBITMAP`: new `IsCropGeometryOutsideImage`) |
| `b519c69e8` | `MagickCore/deprecate.c` | E | `MAGICKCORE_WINGDI32_DELEGATE` (`CropImageToHBITMAP`: new `ClipCropGeometryToImage`) |
| `22c26a2a3` | `MagickCore/deprecate.c` | E | `MAGICKCORE_WINGDI32_DELEGATE` (`CropImageToHBITMAP`: new `CopyCropPixelsToBitmap`, a row loop; say if the objects differ) |
| `9c280ebba` | `MagickCore/deprecate.c` | E | `MAGICKCORE_WINGDI32_DELEGATE` (`ImageToHBITMAP`: new `CopyImagePixelsToBitmap`, a row loop; say if the objects differ) |
| `938b36e87` | `MagickCore/deprecate.c` | DT | `MAGICKCORE_WINGDI32_DELEGATE` (`IsCropGeometryOutsideImage`: ternary dropped; the recipe needs IDENTICAL objects) |
| `0a06d2ecd` | `MagickCore/deprecate.c` | P | `MAGICKCORE_WINGDI32_DELEGATE` (`CropImageToHBITMAP`: new `IsCropPageEmpty`) |
| `51d467238` | `MagickCore/module.c`, new `MagickCore/module-registry-path-private.h` | UB (arm form) | `MAGICKCORE_WINDOWS_SUPPORT` arm of `GetMagickModulePath` (inside `MAGICKCORE_MODULES_SUPPORT` and `MAGICKCORE_INSTALLED_SUPPORT`): moved verbatim into a fragment; `/static` does not define `MAGICKCORE_MODULES_SUPPORT` (studio.h: `_DLL && !_LIB`), so NOT COMPILED is expected there; UB's textual proof is the evidence; a dynamic build with installed support would compile it |

## Results (Windows appends)

| Commit | x64 objects | x86 objects | New warnings | MSVC version | Notes |
|---|---|---|---|---|---|
