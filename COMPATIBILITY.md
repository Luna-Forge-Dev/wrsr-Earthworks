# Compatibility

## Recorded target

Build `0.16.70-terrain-mismatch-choice` targets these versions.

- Workers & Resources: Soviet Republic 1.2.0.9, Steam build 26953348.
- TesmioLoader v0.4.6, with Tesmio API 4.
- Republic Mod Loader 1.0.1 is an optional fallback. Its support for this game version is unverified.

In-game review is pending. The native bindings in this build target 1.2.0.9.

## Loader setup

TesmioLoader is the primary host. Use the installer to put a local build in the loader's `plugins` folder. TesmioLoader v0.4.6 can also find plugin DLLs in subscribed Workshop items. Check the loader log for the DLL version and path if you have both copies.

RML remains an optional path. Use one loader per game session. Do not enable Earthworks in both loaders at once.

## Native hooks

The plugin does not reject a game by executable timestamp or whole-file hash. Each native hook checks its target signature before patching. If a signature does not match, the affected hook must stay disabled and report the failure.

## Evidence

See the [recorded binary identities](docs/game-baseline.json), [in-game compatibility checklist](docs/COMPATIBILITY_TESTING.md), and [terrain mismatch review](docs/TERRAIN_MISMATCH_TESTING.md).
