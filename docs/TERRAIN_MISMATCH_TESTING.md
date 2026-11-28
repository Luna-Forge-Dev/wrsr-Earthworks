# Terrain mismatch review

Use Earthworks `0.16.70-terrain-mismatch-choice`, WRSR 1.2.0.9, and TesmioLoader v0.4.6. Use a disposable republic with the Earthworks buildings.

Start Steam and close the game and TesmioLoader. Run this command in PowerShell.

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "D:\dev\earthworks-mod\Launch-Game.ps1" -GameDirectory "D:\SteamLibrary\steamapps\common\SovietRepublic" -RuntimeDirectory "D:\dev\earthworks-mod\build\0.16.70-terrain-mismatch-choice\tesmio-test"
```

1. Create a small Site, assign an equipped facility, and start the Site. Pause the game while the Site is Running or Waiting. Save to a new slot.
2. Pause the Site, make a manual terrain change, and save to a second new slot. Return to the main menu. Copy `earthworks.dat` from the first slot into the second slot. Keep the native files in the second slot.
3. Load the second slot. Expect the **Terrain changed** dialog. Choose **Load Sites anyway**. Check that the saved Project and Site appear. The Site must show **Review**. Let the game clock advance and check that the Site does no work before review.
4. Save the second slot and reload it. The Site must stay paused and the dialog must stay closed.
5. Return to the main menu and copy the first slot's `earthworks.dat` into the second slot again. Load the second slot and choose **Discard old Earthworks data**. Check that the Sites stay absent and that `earthworks.dat` is gone from the second slot. Reload it. The dialog must stay closed.

Report the result for each choice. The test runtime writes `tesmioloader.log` in the `tesmio-test` folder.
