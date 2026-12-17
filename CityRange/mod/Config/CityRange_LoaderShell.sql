-- Civ6DllLoader: load the Gathering Storm GameCore through the loader shell.
-- The game looks for GameCore DLLs in the Binaries/Win64 folder of the package named by
-- GameCores.PackageId (base row in DLC/Expansion2/Config/Expansion2_Config.xml:
-- PackageId = the expansion's id, DllPrefix = GameCore_XP2). Pointing PackageId at this
-- mod's id makes the game load GameCore_XP2_Shell_FinalRelease.dll from this mod's
-- Binaries/Win64 (loader integration rule). If several loader mods are enabled the last
-- one wins, which is fine: the shell file is the same in all of them.
UPDATE GameCores SET PackageId = 'bd34f631-0f22-4a63-b3bb-015faf3dd5a8', DllPrefix = 'GameCore_XP2_Shell' WHERE GameCore = 'Expansion2';
