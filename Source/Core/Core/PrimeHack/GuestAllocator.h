// SPDX-License-Identifier: GPL-2.0-or-later
// From PrimeHack (https://github.com/shiiion/dolphin); see PROVENANCE.md

#pragma once

#include "Common/CommonTypes.h"
#include "Core/PrimeHack/PrimeMod.h"

namespace prime {

void AllocSwitchGame(Game, Region);
u32 GuestAlloc(u32 size);
u32 GuestAllocAligned(u32 size, u8 bits);

}
