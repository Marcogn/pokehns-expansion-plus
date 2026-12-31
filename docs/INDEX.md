# Documentation index

This repository holds three layers of documentation, written by different
people at different times. If two documents disagree, the one higher in this
list is right about **Heart and Soul Plus**.

## 1. Heart and Soul Plus (this fork): for players

| Document | What it is |
| --- | --- |
| [README](../README.md) | what Plus adds, how to install the patch, the Plus options |
| [At a glance](plus/AT_A_GLANCE.md) | the whole hack on one page: what is new, ported or changed, by what it does for you |
| [FAQ](plus/FAQ.md) | alphas, side quests (who starts them, where, and every prize), catching and fighting on the map, riding Pokémon (the RIDE CAPSULE), the formulas, the item wheel, dynamic weather. Answers are hidden behind spoilers |
| [The story of Red](plus/RED_STORY.md) | every story about Red, Green and Blue: where it starts, who says what, and the whole tale. Hidden behind spoilers |
| [OPTIONS](plus/OPTIONS.md) | every option and challenge, what each choice does and the value a new game starts with. Generated from the code |
| [CHANGELOG](../CHANGELOG.md) | every release of Plus, with the details |

Bugs and ideas: [how to report them](../.github/CONTRIBUTING.md).

## 2. Heart and Soul Plus: for developers

| Document | What it is |
| --- | --- |
| [Soulgold port report](plus/SOULGOLD_PORT_REPORT.md) | what came over from Soulgold, where it lives, what did not and why (Italian) |
| [plans/](plans/README.md) | one plan per feature, with decisions and verifications (Italian) |
| [claude/](claude/) | how the emulator checks are run, and the history of the hardest verifications (Italian) |
| [analysis/](analysis/) | research behind some plans; not needed to implement anything (Italian) |
| [CLAUDE.md](../CLAUDE.md), [.claude/rules/](../.claude/rules/) | working notes for the AI that writes the code (Italian) |

## 3. Heart & Soul (the base game, upstream)

Written for Heart & Soul 2.0.x, before Plus. Still useful for the story, the
credits and the base features, but **not** updated for Plus.

| Document | What it is |
| --- | --- |
| [Original README](hns/README.md) | Heart & Soul's own README and credits |
| [FEATURES.md](../FEATURES.md) | Heart & Soul's feature list and its options |

Where FEATURES.md is out of date for Plus:

- **Overworld Pokémon** are described as background decoration ("just for the
  vibes"). In Plus they are real wild Pokémon: walking into one starts the
  battle, you can throw Balls at them or send your Pokémon to fight them there,
  and some are alphas ([FAQ](plus/FAQ.md)).
- **Level Cap** lists Off / Easy / Hard; the menu says OFF / NORMAL / HARD.
- **Clock Type** and **Alt Shiny** are under the challenge menu there; in Plus
  they are in Options · GENERAL. The Plus options are missing:
  see [OPTIONS](plus/OPTIONS.md).

## 4. pokeemerald-expansion (the engine, upstream)

Developer documentation of the engine Heart & Soul is built on. Not about the
game you play.

| Document | What it is |
| --- | --- |
| [INSTALL.md](../INSTALL.md), [install/](install/) | setting up the toolchain. The target of this fork is `make hns`, not `make modern`. The Discord INSTALL.md mentions is the engine's, not this fork's |
| [tutorials/](tutorials/) | how to add moves, Pokémon, trainers... to the engine |
| [AVAILABLE_FEATURES.md](../AVAILABLE_FEATURES.md) | the engine's feature list |
| [changelogs/](changelogs/), [team_procedures/](team_procedures/), [STYLEGUIDE.md](STYLEGUIDE.md) | the engine team's releases, procedures and code style |
| [CONTRIBUTING.md](../CONTRIBUTING.md), [CREDITS.md](../CREDITS.md) | contributing to the engine (its bug tracker, not ours) and its credits |

These files stay where upstream keeps them, so that merging upstream updates
does not conflict.
