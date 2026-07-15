#pragma once

struct Preset
{
    uint16_t frequency;
    uint8_t band;
    uint8_t mode;
    char name[13];
};

const Preset g_presets[] PROGMEM =
{
    // FM frequencies use 10 kHz units; AM frequencies use kHz. Names are 12 ASCII characters maximum.
    { 8000, FM_BAND_TYPE, FM, "FM SAMPLE 1" },
    { 8250, FM_BAND_TYPE, FM, "FM SAMPLE 2" },
    { 9000, FM_BAND_TYPE, FM, "FM SAMPLE 3" },
    {  594, MW_BAND_TYPE, AM, "AM SAMPLE 1" },
    {  954, MW_BAND_TYPE, AM, "AM SAMPLE 2" },
    { 1134, MW_BAND_TYPE, AM, "AM SAMPLE 3" },
};

const uint8_t g_presetCount = sizeof(g_presets) / sizeof(Preset);
bool g_presetActive = false;
uint8_t g_presetSelected = 0;
int8_t g_currentPreset = -1;
