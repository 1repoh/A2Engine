# Start here — the simple version

Plain language, no assumed knowledge. If you know your way around Visual Studio,
read [SETUP.md](SETUP.md) instead.

## What this is, in one paragraph

A game engine is the program that actually runs a game — it draws the graphics,
plays the sound, works out the physics. *Unreal Engine* is a well-known one,
made by a company called Epic Games. This folder holds a **modified copy** of
Unreal Engine, changed slightly so that the game *A2* will build against it.

You are not downloading a game here. You are downloading the machinery a game
needs, and you have to assemble it yourself.

## The honest warning

Building this takes **one to four hours** of your computer working flat out, and
about **200 GB of free disk space**. There is no shortcut and no pre-built
download. If that is more than you want to spend, stop here — nothing is wrong
with your setup, this is simply what engine source is.

## Rules about sharing this

This matters more than the technical steps, so it goes first.

This is **Epic Games' property**, shared under a licence. You are allowed to have
it because you agreed to that licence. You are **not** allowed to:

- put it on a public GitHub repository,
- upload it anywhere public,
- pass it to someone who has not agreed to Epic's licence.

Breaking this gets the repository taken down and can cost you your Epic account
and your access to the engine entirely. Share it with nobody; point people at
the maintainer instead, who can grant access properly.

## Step 1: Install Visual Studio 2022

Visual Studio is the program that turns source code into a working program. The
free **Community** edition is fine.

When the installer asks which "workloads" you want, tick these three:

- Desktop development with C++
- Game development with C++
- .NET desktop development

Miss these and later steps fail with errors that do not explain themselves. If
you already installed it, reopen the Visual Studio Installer and click
**Modify** to add them.

## Step 2: Download the extra files

In this folder, double-click:

```
Setup.bat
```

A black window opens and starts downloading. **This downloads tens of
gigabytes.** It will look stuck for long stretches. It is not stuck. Leave it
alone until the window closes on its own.

## Step 3: Prepare the project

Double-click:

```
GenerateProjectFiles.bat
```

Quick — a minute or two. When it finishes, a file called `UE5.sln` appears.

## Step 4: Build the engine

Open `UE5.sln`. Visual Studio will take a while just to load it; that is normal.

At the top of the window are two dropdown boxes. Set them to:

- **Development Editor**
- **Win64**

Then go to **Build → Build Solution**.

Now wait. One to four hours. Your fans will be loud. The progress counter will
seem to stall on individual files. Go and do something else entirely.

## Step 5: Connect the game to it

The game is a separate download. Once you have both, right-click the game's
`A2.uproject` file and choose **Switch Unreal Engine version**, then pick *this*
folder.

That tells the game to use the engine you just built instead of a normal one
from the Epic Games Launcher. The game will not build without this.

## When it goes wrong

**"Setup.bat finished in 10 seconds."**
It failed, probably a network problem. Run it again.

**"GenerateProjectFiles.bat says something about .NET."**
You missed a workload in step 1. Go back and add .NET desktop development.

**"The build failed with thousands of errors."**
Scroll up to the *first* error — the rest are usually knock-on effects. Most
first-time failures are a missing workload from step 1.

**"It ran out of memory."**
Too many compiler processes at once for your RAM. This is a settings change;
ask the maintainer rather than guessing.

**"I built the engine but the game still won't build."**
Step 5 did not take, or it points at a different engine folder. Redo it.

## Why not just use normal Unreal Engine?

Because the game's code calls parts of the engine that the standard build keeps
locked away. Those parts are opened up in this fork. Against a stock engine you
get thousands of linker errors, and there is no way around it from the game's
side.
