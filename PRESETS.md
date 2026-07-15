# Frequency presets

Preset data is defined in `ATS_EX/presets.h` and compiled into flash. The initial entries are placeholders.

Each entry contains a frequency, band, mode, and station name:

```cpp
{ 8000, FM_BAND_TYPE, FM, "FM SAMPLE 1" },
{  954, MW_BAND_TYPE, AM, "AM SAMPLE 2" },
```

- FM frequencies use 10 kHz units (`8000` = 80.00 MHz).
- AM frequencies use kHz (`954` = 954 kHz).
- Station names must be ASCII and at most 12 characters.

When the current band, mode, and frequency exactly match an entry, its station name replaces the band and step information on the bottom display line. The battery indicator remains visible. The S-meter and active band/step adjustments take display priority over the station name.

## Controls

- Hold the encoder button: open preset selection.
- Rotate the encoder: select a preset without tuning immediately.
- Press the encoder button: tune to the selected preset.
- Hold the encoder button again: cancel without tuning.

Other buttons are ignored while preset selection is open. Presets cannot yet be added, removed, or renamed from the receiver UI.
