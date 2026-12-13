#ifndef GAME_TIKEI_BIOS_HPP
#define GAME_TIKEI_BIOS_HPP

#include <dolphin/types.h>

extern "C" {
u16 tikeiDataBiosGetWazaId(u16 id);
u8 tikeiDataBiosGetZokuseiDataId(u16 id);
u16 tikeiDataBiosGetFightKoukaId(u16 id);
}

#endif
