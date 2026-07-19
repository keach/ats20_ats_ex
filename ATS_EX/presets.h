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
    { 8000, FM_BAND_TYPE, FM, "TOKYO FM" },
    { 8130, FM_BAND_TYPE, FM, "J WAVE" },
    { 8190, FM_BAND_TYPE, FM, "NHK FM JOGP" },
    { 8250, FM_BAND_TYPE, FM, "NHK FM JOAK" },
    { 8370, FM_BAND_TYPE, FM, "FM TOTSUKA" },
    { 8470, FM_BAND_TYPE, FM, "FM YOKOHAMA" },
    { 8970, FM_BAND_TYPE, FM, "INTER FM" },
    { 9050, FM_BAND_TYPE, FM, "TBS RADIO FM" },
    { 9160, FM_BAND_TYPE, FM, "JOQR FM" },
    { 9300, FM_BAND_TYPE, FM, "JOLF FM" },
    {  558, MW_BAND_TYPE, AM, "RADIO KANSAI" },
    {  594, MW_BAND_TYPE, AM, "NHK AM JOAK" },
    {  810, MW_BAND_TYPE, AM, "AFN TOKYO" },
    {  954, MW_BAND_TYPE, AM, "TBS RADIO" },
    { 1134, MW_BAND_TYPE, AM, "JOQR BUNKA" },
    { 1242, MW_BAND_TYPE, AM, "JOLF NIPPON" },
};

const uint8_t g_presetCount = sizeof(g_presets) / sizeof(Preset);
bool g_presetActive = false;
uint8_t g_presetSelected = 0;
int8_t g_currentPreset = -1;
