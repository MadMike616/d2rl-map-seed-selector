# Hook Inventory — Map Seed Selector

## Plugin metadata

| Field | Value |
|---|---|
| Plugin name | Map Seed Selector |
| Plugin ID | map-seed-selector |
| Release version | 1.1.58 |
| Inventory updated | 2026-12-18 |
| Source revision | v1.1.58 release source; exact commit recorded in release-manifest.json |
| D2R build(s) audited | D2R 3.4.95032 / loader-Core 1.4.1 read-only code; in-game retest pending |
| D2RLoader SDK / Plugin ABI | SDK 0.5.0, ABI 5 |
| Audit status | Complete |

## Scope and method

Inspected all plugin source under `src/`, `CMakeLists.txt`, `README.md`, and the release configuration template. Enumerated native hook-install calls and operating-system hook-install calls, including the validation guards and cleanup paths. UI and lifecycle callbacks that do not install or replace a native or OS target are excluded.

Numeric addresses below are RVAs. Hook-site behavior and guards were checked against the release source. The inventory records source-level targets; no game runtime was launched for this release.

## Hook sites

| Site ID | Type | Target | Address / identifier | Operation | Guard / validation | Source reference | Notes |
|---|---|---|---|---|---|---|---|
| H-01 | Inline | DRLG seed initialization | RVA 0x326E9E | Installs the selected seed at the native seed-initialization path. | Checks the 129-byte DRLG initializer witness at RVA 0x326E89 before installation. | `src/map_seed_selector.cpp` — `InstallSeedHook` | Required seed override hook. |
| H-02 | Inline | Game seed ingress at Game+0x12C | RVA 0x48AADB | Intercepts the seed consumer. | Validates the expected instruction bytes at the hook site before installation. | `src/map_seed_selector.cpp` — `InstallGameSeedIngressHook` | Required seed-selection path. Avoids rewriting an already-matching saved seed. |
| H-03 | Inline | Saved-seed copy A | RVA 0x4210CB | Intercepts the saved-seed copy into Game+0x12C. | Checks the 23-byte witness at RVA 0x4210BA and expected hook-site bytes. | `src/map_seed_selector.cpp` — `InstallEarlierSeedPathHooks` | Required saved-seed path. |
| H-04 | Inline | Saved-seed copy B | RVA 0x532443 | Intercepts the saved-seed copy into Game+0x12C. | Checks the 23-byte witness at RVA 0x532432 and expected hook-site bytes. | `src/map_seed_selector.cpp` — `InstallEarlierSeedPathHooks` | Required saved-seed path. |
| H-05 | Inline | Saved-seed copy C | RVA 0x532B74 | Intercepts the saved-seed copy into Game+0x12C. | Checks the 23-byte witness at RVA 0x532B63 and expected hook-site bytes. | `src/map_seed_selector.cpp` — `InstallEarlierSeedPathHooks` | Required saved-seed path. |
| H-06 | Win32 input-message | Low-level keyboard input for Add Seed prompt (`WH_KEYBOARD_LL`) | N/A | Installs a low-level keyboard hook for prompt navigation and text entry. | Active only while the Add Seed prompt is open; the hook is removed when the prompt closes or the plugin unloads. | `src/plugin.cpp` — `AddSeedKeyboardHook` | Prompt input is consumed only while the prompt is active and the game is foreground. |

## Known collision overlaps

| Other plugin | Shared target | Relationship | Evidence / notes |
|---|---|---|---|
| RuffDood Remote Stash | `WH_KEYBOARD_LL` | Possible shared channel | Both sources install a low-level keyboard hook. The seed selector consumes keys only while its Add Seed prompt is active; no shared native RVA is involved. |

## Audit notes

The required native-hook fingerprints fail closed and disable seed selection when expected bytes do not match. The plugin does not enforce a D2R version number. The optional DRLG post-write observer was removed; remaining native-hook addresses and expected bytes are unchanged from v0.1.53. The prior diagnostic build was checked in-game, but the release build itself was not launched.

Release 1.1.54 review: no native hook, patch, vtable, or OS input/message hook targets changed. Existing validation limits remain applicable.

ABI 5 migration (2026-12-06): source-owned hook sites and expected-byte witnesses are retained from this plugin's own baseline. Rebuilt for D2RLoader 1.4.0-beta. Existing audit limitations remain; in-game verification is pending.

2026-12-07 loader 1.4.1 repair: Explicit native dropdown text/background geometry and style; collapsed dropdown no longer vertically centers inside its expanded reservation. Seed storage and native seed hooks are unchanged. In-game feature/lifecycle checks remain pending. Historical audit notes above describe their stated baseline, not new runtime validation.

2026-12-07 follow-up: Restores the ordinary dropdownbutton artwork used by the original composed selector; keeps the explicit text and geometry fixes. No native interception sites changed. Historical runtime claims above apply only to their named older baseline.


Release preparation 2026-12-08: verified against the authoritative repaired source. Native profiles, assembly adapters, interception addresses and expected byte contracts are unchanged. Only the normal-probability Release build is distributed.

2026-12-17 delete-prompt fix: closes the native `DropdownListContents` panel through the SDK UI message service before opening confirmation. No native interception sites, assembly adapters, or expected byte contracts changed. In-game confirmation is pending.

2026-12-18 release review: native interception sites, byte guards and data formats are unchanged from this plugin’s maintained baseline. Build/package changes introduce no additional hooks. Release-specific automated checks and game-test limits are recorded in the release manifest.
