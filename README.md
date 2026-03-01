# Audo2Midi

## Status

- Status: `Active`
- Role: `Primary runbook`
- Source of truth scope: `Project overview, build entry points, and repository navigation`

`audo2midi` is a Windows-first VST3 plugin project for converting an incoming audio signal into beat-oriented MIDI note events inside a DAW workflow.

The intended user flow is:

1. Insert the plugin on a MIDI-capable track.
2. Route or sidechain an external audio track into the plugin.
3. Analyze the incoming audio for transient peaks.
4. Emit MIDI note events on the hosting track for downstream instruments or drum racks.

## Product Goal

Build a first usable plugin that can:

- accept a routed stereo audio feed from another track
- detect beat-like transients in real time
- generate MIDI note triggers with adjustable sensitivity
- run as a VST3 plugin on Windows in Ableton Live 12 Suite after host validation

Host compatibility is a design constraint, not a solved fact yet. The target host is Ableton Live 12 Suite, and the exact installed build still needs to be captured and validated in-repo before release.

## Current Stack

- C++20
- CMake
- JUCE-based plugin host integration
- VST3 target format
- Repository docs and CI scaffolding from the local starter template

## Repository Layout

- `docs/`: project docs, architecture notes, and future runbooks
- `src/`: plugin source files
- `tests/`: non-realtime tests for beat detection logic
- `tools/`: local documentation and repo hygiene tooling

Key docs:

- `AGENTS.md`: repository collaboration rules for AI agents
- `docs/documentation-guide.md`: documentation taxonomy and update policy
- `docs/reference/plugin-architecture.md`: initial architecture and technical constraints

## Initial Delivery Plan

1. Replace template documentation with project-specific docs.
2. Add the first JUCE/CMake plugin skeleton.
3. Initialize git and create the GitHub remote.
4. Validate local build prerequisites.
5. Iterate on beat detection, MIDI generation, and host behavior in Ableton Live 12.

## Local Setup

The initial build assumes a local JUCE checkout is available and exposed through `JUCE_ROOT`.

Example Windows PowerShell session:

```powershell
$env:JUCE_ROOT = "D:\dev\JUCE"
cmake -S . -B build -G "Visual Studio 17 2022"
cmake --build build --config Debug
```

Documentation checks remain available:

```bash
make setup-check
```

## Near-Term Risks

- Ableton Live 12 routing behavior for audio-input plus MIDI-output plugins must be verified against the exact installed build.
- Real-time-safe beat detection needs to avoid allocations and GUI-thread coupling.
- MIDI note timing, gate length, and duplicate-trigger suppression will need host testing before the first release.
