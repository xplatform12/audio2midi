# Plugin Architecture

## Status

- Status: `Active`
- Role: `Architecture reference`
- Source of truth scope: `Initial plugin design, build assumptions, and host integration constraints`

## Problem Statement

The plugin should transform an incoming audio signal into discrete MIDI beat triggers that can drive a drum rack, sampler, or other MIDI instrument on the host track.

The first implementation targets:

- Windows desktop development
- VST3 plugin format
- a JUCE-based plugin wrapper
- host use inside the user's Ableton Live 12 Suite environment

## Primary Signal Flow

1. Host routes audio from a source track into the plugin input.
2. The processor collapses the input to a mono analysis signal.
3. A lightweight transient detector tracks the envelope and identifies threshold crossings.
4. Each qualified transient emits a MIDI note-on event.
5. A short gate timer emits the matching MIDI note-off event.
6. The generated MIDI stream is consumed by the downstream device chain on the same track.

## Initial Processing Model

- Analysis input: stereo audio buffer
- Analysis method: rectified envelope follower plus threshold crossing
- Trigger controls:
  - threshold
  - minimum retrigger interval
  - output note number
  - velocity scaling
- Output: MIDI note messages only; no meaningful rendered audio output is expected from the first milestone

## Major Constraints

- The audio thread must remain allocation-free during `processBlock`.
- Parameter state must be serializable for DAW project recall.
- Host routing behavior for audio-input and MIDI-output together is not assumed to be identical across DAWs.
- Ableton Live 12 validation is mandatory before any workflow claims are treated as stable.

## Build Assumptions

- CMake configures the project.
- JUCE is provided from a local checkout through `JUCE_ROOT`.
- The first committed stack favors a clear local build path over dependency bootstrapping automation.

## Planned Next Iterations

- Add a dedicated sidechain bus if host testing requires it.
- Split beat analysis into a reusable engine that can be unit tested outside the plugin wrapper.
- Add timing controls for gate length, quantization, and note mapping.
- Add host validation notes under `docs/runbooks/` once the exact DAW build is confirmed.
