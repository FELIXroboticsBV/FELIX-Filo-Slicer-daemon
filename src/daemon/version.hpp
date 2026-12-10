
/**
    Version notes
    ============================================

    0.1.0 (16.11.2026):
        - initial release of the orca daemon it supports slicing using all of our printers + filaments + quality presets

    0.1.1 (10.12.2026):
        - adds new -i start up option that list info about API
        - removes useless parameters from the slice command
        - adds new command `clear_plate` which will clear the printing plate from all loaded models

*/

#pragma once
constexpr const char* DAEMON_VERSION = "0.1.1";