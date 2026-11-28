# Change log

## 0.16.90-autosave-native-save-hook — 28 November 2026

- Save Earthworks companion data from the shared native save routine after it returns, covering autosave and other native save paths that the frame-polled save flag could miss.
- Keep the existing atomic companion write and terrain fingerprint check. The game's `saved_last` exit snapshot remains intentionally skipped.

## 0.16.87-delayed-facility-identity — 28 November 2026

- Wait three seconds after a loaded world becomes ready before resolving saved facility links or warning about unresolved assignments. Hold the Site scheduler until that first check finishes.


## 0.16.70-terrain-mismatch-choice — 28 November 2026

- Ask the player whether to load or discard saved Earthworks data when the terrain fingerprint differs.
- Pause restored active Sites for terrain review. Keep the saved Earthworks data while the player decides.

## 0.16.69-wrsr-1.2.0.9 — 28 November 2026

- Updated the native frame, world, facility, terrain, save, input, and UI bindings for WRSR 1.2.0.9.
- Targeted TesmioLoader v0.4.6 with Tesmio API 4. In-game review is pending.

## 0.16.64-release-candidate — 14 November 2026

- Moved Site centroid calculation into the core planning module.
- Kept detailed click-routing and table-wheel traces in Developer UI builds. The player build omits these diagnostic messages.
- Added a versioned package with source, license texts, compatibility notes, and known issues.

## 0.16.63-distance-based-facility-contribution

- Added optional distance-based facility contribution with editable Close, Medium, and Far thresholds.
- Set the candidate rate to 250 m³ per in-game day for each displayed vehicle Speed/Level point at 1×.
- Added the candidate release scope and player-run review checklist.

## Earlier development builds

Earlier builds added polygon Sites, per-point heights, Site editing, named Projects, facility assignment, terrain execution, persistence, and Small, Medium, and Large facilities. The [stage review log](docs/STAGE_REVIEWS.md) records their changes and acceptance status. It also lists checks that remain unverified.
