# Changelog

## [2.0.0] - 2026-12-09

### Added

- Completed the frontend migration to Borealis for a native Horizon OS interface, including `AppletFrame`, a virtualized `RecyclerFrame`, native focus highlighting, and controller button hints.
- Added SteamGridDB search with the native Switch software keyboard (`swkbd`) through Borealis `ImeManager`.
- Added asynchronous SteamGridDB cover browsing and local image import from `sdmc:/config/boxart-nx/import/`.
- Added automatic image normalization to strict 256x256 JPEG Baseline files no larger than `0x20000` bytes, saved under `sdmc:/config/boxart-nx/covers/` for the lightweight `ns-mitm` sysmodule.

### Changed

- Bumped frontend NACP, sysmodule toolbox metadata, and SteamGridDB user-agent version to 2.0.0.
