# Code Health Refactoring Campaign

A structured, measurable campaign to reduce technical debt in ImageMagick, designed so
that the work can be distributed across many agents. It follows the set-up of an earlier
campaign on another code base, which took every scored file there to Code Health 10.00.

Every task is scoped to **one file**, bounded by a **catalogue of
transformations** that grows by proposal ([`PLAYBOOK.md`](PLAYBOOK.md)), judged by an **external metric**
(CodeScene Code Health) rather than by taste, and checked by a **differential oracle**
that demands byte-identical behaviour ([`ORACLE.md`](ORACLE.md)).

---

## Baseline

Measured on 2026-10-24 at commit `3a0baebda`, with `cs-mcp` 1.5.12, across every `.c`
and `.cpp` file in the library subsystems. Tests, fuzzers, demos, PerlMagick, API
examples and the website are excluded. The server no longer reports the version of the
CLI it uses internally, so no `cs` version is recorded. The library sources are those
of the previous baseline (2026-09-29, `cs-mcp` 1.5.6); every file scores the same,
except `coders/png.c`, which that sweep recorded as unscorable because its request was
dropped, and which scores 1.00.

| Band | Score | Files |
| --- | --- | ---: |
| **Red** - severe debt | 1.0 - 3.9 | **103** |
| **Yellow** - problematic debt | 4.0 - 8.9 | 132 |
| Green | 9.0 - 9.9 | 38 |
| Optimal | 10.0 | 23 |
| **Total scored** | | **296** |

| Subsystem | Files | Mean | Red | Yellow | Green | Optimal |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `MagickCore/` | 95 | **4.36** | **51** | 35 | 6 | 3 |
| `coders/` | 146 | 6.22 | 41 | 77 | 23 | 5 |
| `MagickWand/` | 34 | 6.59 | 11 | 10 | 8 | 5 |
| `Magick++/lib/` | 19 | 8.89 | 0 | 9 | 0 | 10 |
| `filters/` | 1 | 8.14 | 0 | 1 | 0 | 0 |
| `utilities/` | 1 | 9.00 | 0 | 0 | 1 | 0 |

**Take the numbers from the JSON, not from this table.**
[`codehealth-baseline.json`](codehealth-baseline.json) is the committed baseline and is
replaced only by a deliberate re-measurement; earlier baselines stay in git history.
`python3 tools/codehealth_sweep.py` writes `codehealth-current.json` beside it, with the
date, the commit and the tool versions.

The debt is concentrated in MagickCore: more than half its files are Red, and its worst
score 1.02-1.14 (`display.c`, `pixel.c`, `xwindow.c`, `fx.c`).

### Close-out measurement (2026-12-11)

Campaign B's MagickCore work ended with PRs #150 and #151 (merged 2026-12-11). Two
sweeps were then run with `tools/codehealth_sweep.py` (unchanged since the baseline
commit; default scope, `--chunk 8`) through the same `cs-mcp` 1.5.16 binary. The server
does not report the version of the `cs` CLI it uses internally, as at 1.5.12, so no `cs`
version is recorded. Both sweeps scored every file (0 unscorable).

- [`codehealth-baseline-rescored.json`](codehealth-baseline-rescored.json): the
  baseline commit `3a0baebda` re-scored with `cs-mcp` 1.5.16. All 296 files score
  exactly as in `codehealth-baseline.json` (1.5.12), so the committed baseline stays
  valid for comparison with 1.5.16 figures. `codehealth-baseline.json` is unchanged.
- [`codehealth-final-2026-12-11.json`](codehealth-final-2026-12-11.json): `main` at
  `00e31d1d9f` (after #151), `cs-mcp` 1.5.16.

| Subsystem | Baseline, 1.5.12 (`3a0baebda`) | Baseline re-scored, 1.5.16 | Final, 1.5.16 (`00e31d1d9f`) |
| --- | --- | --- | --- |
| `MagickCore/` (`.c`) | 95 files, mean 4.36; 51 / 35 / 6 / 3 | the same | **318 files, mean 9.93; 0 / 0 / 66 / 252** |
| `coders/` | 146, 6.22; 41 / 77 / 23 / 5 | the same | the same |
| `MagickWand/` | 34, 6.59; 11 / 10 / 8 / 5 | the same | the same |
| `Magick++/lib/` | 19, 8.89; 0 / 9 / 0 / 10 | the same | the same |
| `filters/` | 1, 8.14; 0 / 1 / 0 / 0 | the same | the same |
| `utilities/` | 1, 9.00; 0 / 0 / 1 / 0 | the same | the same |
| All | 296, 5.85; 103 / 132 / 38 / 23 | the same | 519, 8.63; 52 / 97 / 98 / 272 |

Bands are red / yellow / green / optimal. The scope was MagickCore only: outside it the
one per-file change is `coders/dps.c`, 7.45 to 7.46 (a caller changed by the
`XFreeResources` bundle, `2902295c87`); no subsystem mean moves. The 95 MagickCore files
of the baseline all still exist and now average 9.97; the other 223 were split off them.
252 of the 318 `.c` files are at 10.

The sweep does not score headers. Scored separately with `tools/ch.py` (`cs-mcp`
1.5.16, same day), MagickCore's 664 headers at `00e31d1d9f` give 502 scores (mean 9.96;
0 red, 5 yellow, 18 green, 479 optimal) and 162 files without a score ("Could not
determine Code Health score", asked three times): 145 hold no function body, the other 17
are fragments included in place or `static const` tables. `.c` and `.h` together: 820
scored files, mean 9.95, 731 at 10, none red; the 5 yellow files are OpenCL kernel
headers. Every MagickCore file below 10 has a row in the playbook's *Known plateaus*
naming the owner's ruling that holds it there (for six kernel fragments campaign A
re-cut on 2026-12-03, the 2026-12-07 kernel ruling's reason, pending confirmation).

---

## The central risk

ImageMagick is a library that other programs depend on, and its output is compared
byte for byte by many of them. A refactoring that shifts one pixel by one unit, rounds
one value differently, or changes one message is a regression that no compiler warning
will catch, and that `make check` would not catch either: most of its tests only check
that a command succeeded.

**The oracle is what proves behaviour was preserved.** It runs about 9,500 command lines
on the base build and on the candidate and requires identical exit status, stdout, stderr
and output bytes. Scoped to one function (`oracle.py run --function`), it takes seconds,
so it runs after every commit.

**The oracle only protects what it reaches.** Mutation testing
([`MUTATION.md`](MUTATION.md)) measured how often it notices a deliberate change: in
MagickCore, 77% of mutants on executed lines in the 25 largest files, 68% in the rest,
and much less in code the catalogue never drives. That is why the backlog ranks files by
protection first and by Code Health second.

---

## Scope and phases

**Phase 0 - the safety net** *(done)*. The oracle, mutation testing of it across every
compiled MagickCore file, the guard and CodeScene tools, the baseline.

**A preliminary pilot** is kept on the branch `night1-refactoring`. It ran with a
different catalogue and is excluded from the campaign: nothing it taught is in the
playbook, and agents do not read it.

**Phase 1 - pilot on ready MagickCore files.** Start with `resize.c`, then the other
ready image-processing files in [`BACKLOG.md`](BACKLOG.md). This phase tests whether the
recipes and the verification loop work for ImageMagick, on files where a mistake is
caught.

**Phase 2 - the rest of MagickCore.** Check-per-function files with their mutants run
first; needs-cases files after the catalogue is extended for them.

**Phase 3 - the other subsystems.** The MagickWand command-line files are reachable now.
The coders need their delegate libraries and per-format corpus files, which is easier on
Linux. The Wand and Magick++ APIs need a harness that calls them. Do not generate tasks
for these until Phase 1 has shown the pipeline works and the per-file cost is known.

**Platform code** - X11 (`display.c`, `xwindow.c`, `widget.c`, `animate.c`), OpenCL
(`accelerate.c`, `opencl.c`) and Windows (`nt-base.c`, `nt-feature.c`) - is not compiled
on the macOS reference machine and is out of scope until the campaign moves to a machine
that builds it.

---

## Rules for every agent

1. Apply **only** the recipes in [`PLAYBOOK.md`](PLAYBOOK.md). Nothing else.
2. **One recipe, one function, one commit.**
3. Re-measure after every commit. If the score did not improve, run
   `python3 tools/ch.py --review <file>` and keep the change only when the targeted
   function left a smell category or its complexity dropped. Otherwise revert.
4. Never change literals, arithmetic, comparisons, types, the order of side effects,
   anything public, or anything touching OpenMP. See [`AGENTS.md`](../../AGENTS.md).
5. Found a bug? **Report it, do not fix it.**
6. **4.00 leaves the Red band; it is not the finish line.** Keep applying the catalogue
   until no legal recipe raises the score further, then record where the file plateaued
   and why. The target is 10.00.
7. Blocked, confused, or the function is not reached by any case? **Stop and report.**
   An unfinished task is a fine outcome.

---

## Definition of done, per file

- Code Health at its plateau - no legal recipe raises it further - with the figure and
  the reason recorded in the backlog, and in the playbook's *Known plateaus* if it is
  below 10.00.
- `tools/oracle/build.sh cand` succeeds.
- `python3 tools/refactor_guard.py <file>`, and `--calls` after any extract or split,
  after every commit.
- `python3 tools/oracle/oracle.py run --function <Function>` clean after every commit,
  and `python3 tools/oracle/oracle.py run` clean before the branch is pushed.
- One function per commit, message format `refactor(<file>): simplify <function>`.
- A final `python3 tools/ch.py --review <file>` in the report.

---

## Tracking progress

```bash
python3 tools/codehealth_sweep.py                 # writes codehealth-current.json
python3 tools/codehealth_sweep.py --only MagickCore/
```

Compare the result against the committed baseline to see what the campaign has bought.
Record the tool versions with any figure you report: scores move between CodeScene
releases.

---

## Files in this directory

| Path | Purpose |
| --- | --- |
| [`README.md`](README.md) | This charter |
| [`PLAYBOOK.md`](PLAYBOOK.md) | The catalogue of allowed transformations, and how it grows |
| [`BACKLOG.md`](BACKLOG.md) | Every MagickCore file ranked by protection and Code Health |
| [`ORACLE.md`](ORACLE.md) | The differential oracle: what it runs, what it compares |
| [`MUTATION.md`](MUTATION.md) | How well the oracle notices changes, file by file |
| [`VERIFICATION.md`](VERIFICATION.md) | The plan: three builds, three levels of evidence, the per-function readiness gate |
| [`HARNESS-SPLIT.md`](HARNESS-SPLIT.md) | The harness phase: which machine owns which file, the per-file procedure, rules for shared files |
| [`codehealth-baseline.json`](codehealth-baseline.json) | The committed baseline sweep (2026-10-24, `cs-mcp` 1.5.12) |
| [`codehealth-baseline-rescored.json`](codehealth-baseline-rescored.json) | The baseline commit re-scored with `cs-mcp` 1.5.16 (2026-12-11); identical file by file |
| [`codehealth-final-2026-12-11.json`](codehealth-final-2026-12-11.json) | The close-out sweep of `main` after #151 (`cs-mcp` 1.5.16) |
| [`KICKOFF.md`](KICKOFF.md) | For the owner: preparing the Windows desktop and the prompt that starts a session |
| [`PORTING.md`](PORTING.md) | Moving the campaign to Linux (WSL2): what changes, what to measure again |
| `tasks/M01..M13` | One task file per Phase 1 file, generated by `tools/make_task.py` |

Repo-root files that agents read: [`../../AGENTS.md`](../../AGENTS.md) (all harnesses)
and [`../../CLAUDE.md`](../../CLAUDE.md) (Claude Code).

## The tools

| Tool | What it answers |
| --- | --- |
| `tools/oracle/oracle.py run [--function F]` | Is behaviour byte-identical to the base? |
| `tools/oracle/casemap.py F` | Which cases execute function `F`? |
| `tools/oracle/mutate.py` | Would the oracle notice a change here? |
| `tools/refactor_guard.py <file>` | Did any literal change? |
| `tools/ch.py [--review] <file>` | What is the Code Health, and which smells remain? |
| `tools/codescene_precommit.py` | Does the staged change lower any file's Code Health? Runs on every commit through `.githooks/pre-commit` after `git config core.hooksPath .githooks` |
| `tools/codehealth_sweep.py` | Where does the whole codebase stand? |
| `tools/make_task.py ID file` | Writes a task file: smells, targets, cases and mutants per function |
