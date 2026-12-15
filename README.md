# Rayman Origins NX

Fan project trying to port the PC version of Rayman Origins to the Nintendo Switch using static recompilation (x86 -> ARM64) and libnx.

## What works right now
- Basic libnx project setup and automated .nro build via GitHub Actions
- Checking if bundle_PC.ipk exists on the SD card (sdmc:/switch/RaymanOrigins/bundle_PC.ipk) and verifying the UbiArt header

## Todo
- Static recompilation of Rayman Origins.exe (x86 to ARM64)
- DirectX 9 to Vulkan / NVN graphics translation
- Sound (audout) and Joy-Con / Pro Controller input

## How to test
1. Put RaymanOrigins.nro into sdmc:/switch/RaymanOrigins/ on your Switch SD card.
2. Put your own bundle_PC.ipk from the PC version into the same folder.
3. Launch it through the Homebrew Menu (use Title Override for full RAM access).

## Note
No copyrighted game files or assets are included in this repo. You need your own copy of bundle_PC.ipk.
