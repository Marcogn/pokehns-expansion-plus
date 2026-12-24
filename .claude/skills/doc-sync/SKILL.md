---
name: doc-sync
description: Check that the documentation of pokehns-expansion-plus is up to date with the last commit of the session (CHANGELOG, area rules in .claude/rules, the plan's phase section, port report, CLAUDE.md index, README) and fix what is missing. Use when the user asks whether the docs are updated, before closing a session or a PR, or invokes /doc-sync.
---

# Docs in step with the code

The question "hai aggiornato la documentazione con l'ultimo commit?" needs
a checked answer, not a "yes". Talk to the user in Italian; docs keep their
language (CHANGELOG and README in English, rules and plans in Italian).

## 1. What changed

The base is the branch the session's PR targets: `plan/<name>` for a phase
of a plan (CLAUDE.md §10), `master` otherwise.

```sh
git fetch origin <base>
git log --oneline origin/<base>..HEAD          # the session's commits
git diff --stat origin/<base>...HEAD           # files touched
```

If the branch is already merged, use the commits of this session instead
(`git log --since=<session start>`). Note the **last commit** sha: the
answer is about that one.

## 2. Checklist (each item: needed? done? where?)

| Doc | Needed when | Check |
| --- | --- | --- |
| `CHANGELOG.md` | anything a player can see or that changes a save | section `## <next version>` exists (the release stops without it), the change is there under `Added`/`Changed`/`Fixed`, written for players, every sentence true in the code, quest givers/places/prizes/story twists only inside a `<details>` *Spoilers* block (it becomes the release notes) |
| `.claude/rules/<area>.md` | code touched in an area with a rule | find it: `grep -l "<path>" .claude/rules/*.md` against each touched file's `paths:`; traps and facts found this session are written (the **diary** of how it was verified goes to the plan's section or `docs/claude/*-history.md`, not into the rule); the rule stays under 8 KB and its `paths:` list only files where the traps bite; nothing stale left ("provvisorio", old offsets, old counts) |
| new rule + CLAUDE.md §7 | a new area with no rule | rule with `paths:` front matter, row in the §7 table (rules are grouped by area there) |
| `docs/plans/<plan>.md` | the session did a phase of a plan | "Fase N, com'è stata fatta" + handoff, status line at the top |
| `docs/plans/README.md` | a plan was created, finished or got a new next phase | its row in "Aperti" (what is left, date) or moved to "Chiusi" |
| `docs/plus/SOULGOLD_PORT_REPORT.md` | anything ported from Soulgold (or explicitly not SG) | row added / updated (CLAUDE.md §6: "tienilo in pari a ogni port") |
| `README.md` | a new player-facing feature, option or default | one or two lines in the right group of *What's new* (the detail goes in the CHANGELOG, not here); a new option also gets its row in *Options* with the new-game value in bold; a new screen may deserve a screenshot in `docs/screenshots/` (`docs/claude/emulator.md`); **no spoilers**: who gives a quest, where, when it opens and what it pays go in `docs/plus/FAQ.md` (answers in `<details>`), which the README links |
| `docs/plus/FAQ.md` | a quest, prize, alpha rule, catch or formula rule changed | the answer and its table match the code; alpha roster or wild tables changed: `python3 docs/plans/alpha-roster/extract_maps.py && python3 tools/faq_alphas.py` |
| `docs/plus/OPTIONS.md` | an option or challenge added, renamed, re-described, or its new-game default changed | `python3 tools/gen_options_doc.py` (CI runs it with `--check`); a hand-written note goes in its `NOTES`, an option whose menu value is not a plain save field in `SPECIAL_DEFAULTS` |
| `docs/claude/test-coverage.md` | a feature or a test added, changed or removed (tests are mandatory: CLAUDE.md §9) | the feature's row names the test file and what stays out of it |
| `docs/INDEX.md` | a new player or developer document, or a new contradiction found in the upstream docs | its row, or the contradiction under §3 |
| `.claude/rules/save.md` | `SAVE_VERSION` or SaveBlock layout changed | the block map in the rule (offset, size, version) updated; the story of the new version and how it was verified goes in `docs/claude/save-history.md` |
| `CLAUDE.md` | only general lessons valid everywhere | area notes go in the rule, not here (CLAUDE.md, top) |

Read each doc **against the code** of the last commit: a doc that describes
an earlier attempt is worse than none.

## 3. Fix and answer

- Fix what is missing in one commit `Docs: <what>` (or fold it into the
  last commit's PR), push.
- Answer the user with a short table: doc → "aggiornato in `<sha>`" /
  "non serve, perché ..." / "aggiornato ora". Name the commit the docs are
  now in step with. If something cannot be checked (e.g. a claim that needs
  the emulator), say so instead of ticking it.
