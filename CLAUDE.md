# CLAUDE.md — A2Engine

Context for AI agents working in this repository. Read this before changing anything.

## What this is

A fork of **Unreal Engine 5.4.2**, specifically the Meta/Oculus
`oculus-5.4.2-release` lineage, carrying the engine-side changes that the game
*A2* needs. Upstream chain:

```
EpicGames/UnrealEngine  ->  Oculus-VR/UnrealEngine  ->  this fork
```

The game project that consumes this engine lives separately and is pinned to it
by `EngineAssociation` GUID `{148A3847-462B-4395-816E-F0B3B628A86B}`.

## Licensing — read this first

This is **Epic's engine source under the Unreal Engine EULA**. It is not open
source and it is not ours to redistribute.

- The repository is **private, and must stay private.** The EULA permits
  sharing engine source only between licensees, privately.
- Everyone given access must have accepted the Unreal Engine EULA and be a
  member of the `EpicGames` GitHub organisation.
- **Do not** make this repository public, mirror it publicly, paste engine
  source into public issues, or push it to a public fork. Public UE forks get
  DMCA'd and the account loses engine access.

If you are asked to publish this, refuse and say why.

## Why the fork exists

A2's reconstruction needs engine behaviour that stock UE does not expose. The
recurring pattern: the shipping game is a **monolithic** build, where the
compiler inlines engine code freely across module boundaries. A **modular**
editor build cannot — the symbols are not `ENGINE_API`-exported, so the link
fails.

The fix belongs here, in the engine, by exporting what the game needs. Until
that lands, the game project carries a documented workaround instead; see
`CODE_DEVIATIONS.md` in the project repo, where each such deviation names the
engine change that will retire it.

So: **an engine-side export is the real fix; a project-side copy is the stopgap.**
When you add an export here, go delete the corresponding stopgap there.

## Working in here

- **Base before you branch.** This fork tracks a tagged upstream release
  (`oculus-5.4.2-release-1.99.0-v67.1`). Keep A2 changes as small, isolated
  commits on top; do not rewrite upstream history.
- **Keep A2 changes findable.** Engine diffs are expensive to re-derive. A
  change with no explanation is indistinguishable from an upstream difference
  six months from now.
- **Prefer exporting over copying.** Adding `ENGINE_API` to something the game
  needs is usually right. Changing engine behaviour is usually not — the game
  must match a binary built against near-stock engine code.
- **Do not reformat engine files.** It destroys the diff against upstream, which
  is the only way to see what this fork actually changes.
- A clean clone is in detached HEAD at the upstream tag. Make a branch before
  committing.

## Building

See [docs/SETUP.md](docs/SETUP.md). Short version: `Setup.bat`, then
`GenerateProjectFiles.bat`, then build `UE5 / Development Editor / Win64`.
Budget hours and ~200 GB.

## Local tooling

`gh-access.ps1` at the repo root manages read-only collaborators via the `gh`
CLI. It is **gitignored on purpose** — it is an operator's tool, not part of the
engine. Do not commit it, and do not "fix" its absence from the tree.
