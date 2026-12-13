# Building A2Engine

Engine build instructions. If you only want to build the *game*, you still need
this done first — the game cannot build against a stock engine.

## Access

This repo is private and stays private: it is Unreal Engine source under Epic's
EULA, shareable only between licensees. Before you can be given access you need
an Epic Games account linked to GitHub with the UE EULA accepted, which places
you in the `EpicGames` organisation. Ask the maintainer; access is granted per
person, not per team.

## Requirements

| | |
|---|---|
| OS | Windows 10/11 x64 |
| Visual Studio | 2022, with **Desktop development with C++**, **Game development with C++**, and **.NET desktop development** |
| Disk | ~200 GB free. The source is ~12 GB; the built engine is far larger |
| RAM | 32 GB recommended; 16 GB survives but shader compiles will thrash |
| Time | 1–4 hours for a first full build, depending on core count |

## Steps

```bat
Setup.bat
```

Downloads binary dependencies — tens of GB. This is the step people think has
hung. It has not.

```bat
GenerateProjectFiles.bat
```

Produces `UE5.sln`.

Then build in Visual Studio:

- Solution configuration: **Development Editor**
- Solution platform: **Win64**
- Target: **UE5**

Or from the command line:

```bat
Engine\Build\BatchFiles\Build.bat UE5Editor Win64 Development
```

## Registering the engine

The game project resolves its engine by GUID, so a built engine still has to be
registered locally. The simplest route: right-click the game's `A2.uproject`,
choose **Switch Unreal Engine version**, and select this engine's root folder.

That rewrites the GUID in `A2.uproject` to match your machine. Do not commit
that rewrite — it is local to you.

## What this fork changes

The A2 changes sit on top of the upstream tag
`oculus-5.4.2-release-1.99.0-v67.1`. To see exactly what differs:

```bat
git diff oculus-5.4.2-release-1.99.0-v67.1..HEAD --stat
```

Most changes exist to export symbols the game's reconstructed code calls.
Shipping A2 is a monolithic build, where such calls are inlined across module
boundaries; a modular editor build needs them `ENGINE_API`-exported or it will
not link. Each export here retires a documented workaround in the game repo's
`CODE_DEVIATIONS.md`.

## Troubleshooting

**`Setup.bat` fails or stalls partway**
Usually a network timeout mid-download. Re-run it; it resumes rather than
restarting.

**`GenerateProjectFiles.bat` reports a missing .NET SDK**
The .NET desktop development workload is missing from Visual Studio. Add it via
the Visual Studio Installer → Modify.

**The build runs out of memory**
Lower parallelism. In `BuildConfiguration.xml` set `MaxParallelActions`, or
raise `NumUnusedShaderCompilingThreads` in the project's engine config to leave
cores idle.

**The game project still will not link after a successful engine build**
The engine was built but not registered, or registered to a different engine
root. Redo "Switch Unreal Engine version" and confirm `A2.uproject` points at
this folder.
