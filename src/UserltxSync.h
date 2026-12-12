#pragma once

void UpdateSettingsInUserLtx();
void SyncSettingsFromUserLtx();



void InitDisplayVidModes();


extern std::vector<std::string> g_vidModesUserLtx;
extern std::vector<std::string> g_vidModesUi;