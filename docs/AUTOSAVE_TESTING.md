# Autosave persistence check — 0.16.90

Use a disposable republic that can load the Earthworks facilities. Do not use a normal republic that depends on unavailable Workshop content.

## Launch

Start Steam, close the game, then run this full PowerShell command:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "D:\dev\earthworks-mod\Launch-Game.ps1" -GameDirectory "D:\SteamLibrary\steamapps\common\SovietRepublic" -RuntimeDirectory "D:\dev\earthworks-mod\build\0.16.90-autosave-native-save-hook\tesmio-test"
```

Before loading the republic, check `tesmioloader.log` in that runtime directory. Confirm it loads `0.16.90-autosave-native-save-hook` from the specified runtime and reports the `native-save completion` binding.

## Check save and restore

1. Load the disposable republic. Create a draft Site and a queued Site with a distinctive name, then make a manual save. Confirm the corresponding native save slot contains `earthworks.dat` and the log reports `durable state saved after native save completion`.
2. Leave the republic running until the next autosave. Confirm the log reports the same companion-save message after the autosave and that the updated `autosaveN` slot contains `earthworks.dat` with a recent timestamp.
3. Load that autosave through the game’s load menu. Confirm the draft, queued Project/Site, distinctive name, and saved progress return. If the terrain fingerprint matches, the log should say the companion state was restored after the fingerprint matched.
4. Use Save As to create a differently named slot. Confirm the new slot receives its own `earthworks.dat`, then load it and confirm the same Earthworks state returns.
5. Exit the republic. Confirm the log still reports that the `saved_last` exit snapshot was skipped.

Record manual save, autosave, autosave reload, Save As, and Save As reload as passed, failed, or pending. If a save fails, send the matching timestamped lines from `tesmioloader.log` and the affected slot name. The agent did not run any of these in-game checks.
