# Earthworks Planning candidate

This is a release-candidate package. Use a disposable save for review. It is not a public release.

The package targets Workers & Resources: Soviet Republic 1.2.0.9 (Steam build 26953348) and TesmioLoader v0.4.6. In-game compatibility checks are pending.

## TesmioLoader installation

TesmioLoader is the primary host. These steps install a local copy of Earthworks.

1. Close the game and TesmioLoader.
2. Install TesmioLoader v0.4.6 in the game folder.
3. Double-click `Install-TesmioPlugin.cmd`. It runs the PowerShell installer, detects the Steam library or asks for the folder, and leaves the result visible in the open window. Advanced users can run `Install-TesmioPlugin.ps1` directly.
4. Start TesmioLoader, then start the game through it.

The installer copies the DLL and enables Earthworks in TesmioLoader. TesmioLoader v0.4.6 also scans subscribed Workshop items. If a subscribed copy includes an older Earthworks DLL, follow the [compatibility checklist](COMPATIBILITY_TESTING.md) to test the local copy. Do not load Earthworks through RML in the same session.

## Optional RML installation

Use RML only if you do not use TesmioLoader for this session. Add this package as an RML mod, then enable both its content and the plugin in the RML playlist. Do not enable both loaders at once.

## Candidate limits

- Fuel storage and refuelling are not included. The facility tank is decorative.
- Terrain work does not consume fuel, money, or quarried stone.
- The plugin checks each native hook signature before it installs that hook. A failed signature disables the affected hook.
- Test the candidate in a disposable save. Report the release-candidate version from `VERSION` with loader logs and game behavior.

## Source and notices

The corresponding source, build files, dependency pins, and authored building assets remain available in the project repository. `THIRD_PARTY_NOTICES.md` lists third-party sources and licenses. License texts are in `LICENSES`.

Read `COMPATIBILITY.md`, `KNOWN_ISSUES.md`, and `CHANGELOG.md` before review.
