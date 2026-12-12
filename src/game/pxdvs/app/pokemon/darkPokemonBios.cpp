#pragma force_active on
#include <game/pxdvs/app/pokemon/darkPokemon.hpp>
#include <game/pxdvs/app/deck/deck_layout.hpp>
#include <game/pxdvs/app/hero/hero.hpp>

extern "C" {
void* deckGetDeckDarkPokemon(u32);
u32 deckGetDarkPokemonSize();
struct FIGHT_FLOOR;
u32 fightFloorGetStatus(FIGHT_FLOOR*, u16, u16, u16);
u32 savedataGetStatus(void*, u16);
extern u16 darkPokemonList[];
extern u32 darkPokemonList_number;
u16* darkPokemonListBiosGetDPList(u16);
u16 darkPokemonBiosGetInitDarkPoint(u16);

u16 darkPokemonListBiosGetPokemonID(u16 id) {
    u16* entry = darkPokemonListBiosGetDPList(id);
    if (entry) return *entry;
    return 0;
}

u16* darkPokemonListBiosGetDPList(u16 id) {
    if (id >= darkPokemonList_number) return 0;
    return darkPokemonList + id;
}

s32 darkpokemonBiosGetScenarioNum() {
    u16 i;
    s32 count = 0;
    for (i = 0; i < deckGetDarkPokemonSize(); i++) {
        DeckDarkPokemon* entry = (DeckDarkPokemon*)deckGetDeckDarkPokemon(i);
        if (entry && entry->isScenarioPokemon()) count++;
    }
    return count;
}

s32 darkPokemonBiosGetSteps(u16 id) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon == 0) return 0;
    return (u16)pokemon->getWalkCount();
}

void darkPokemonBiosSetSteps(u16 id, u16 steps) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon) pokemon->setWalkCount(steps);
}

void darkPokemonBiosSetInfomation(u16 id, u16 level) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon) pokemon->setSnatchInfoLevel(level);
}

u32 darkPokemonBiosGetRnd(u16 id) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon) return pokemon->getRnd();
    return 0;
}

void darkPokemonBiosSetRnd(u16 id, u32 rnd) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon) pokemon->setRnd(rnd);
}

s8 darkPokemonBiosGetStatusRnd(u16 id, s32 index) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon) return pokemon->getStatusRnd(index);
    return 0;
}

void darkPokemonBiosSetStatusRnd(u16 id, s32 index, s8 value) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon) pokemon->setStatusRnd(index, value);
}

u8 darkPokemonBiosGetFightFlag(u16 id) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon && pokemon->getStatus() >= darkStatus1) return 1;
    return 0;
}

void darkPokemonBiosSetFightFlag(u16 id) {
    u32 floor;
    u32 catchId;
    DarkPokemon* pokemon;
    Hero* player;
    u8 count;
    pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon) {
        floor = fightFloorGetStatus(0, 0, 0x4a, 0);
        catchId = pokemon->getCatchFloorId();
        if (pokemon->getStatus() == darkStatus0 && catchId != 0xb5) {
            player = (Hero*)savedataGetStatus(0, 2);
            count = player->getMeetDarkPokemonCount();
            player->setMeetDarkPokemonCount(count + 1);
            pokemon->setSnatchIndex(count);
            pokemon->addStatus(darkStatus1);
            pokemon->setCatchFloorId(floor);
            pokemon->setUpdate(true);
        }
        if (catchId == 0xb5) {
            pokemon->addStatus(darkStatus1);
            pokemon->setCatchFloorId(floor);
            pokemon->setUpdate(true);
        }
    }
}

u8 darkPokemonBiosGetSnatchSuccessFlag(u16 id) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon && pokemon->getStatus() >= darkStatus3) return 1;
    return 0;
}

u8 darkPokemonBiosGetReliveFlag(u16 id) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon && pokemon->getStatus() == darkStatus4) return 1;
    return 0;
}

void darkPokemonBiosSetReliveFlag(u16 id) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon) pokemon->setStatus(darkStatus4);
}

bool darkPokemonBiosGetInformationFlag(u16 id) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon) return pokemon->isInformation();
    return false;
}

void darkPokemonBiosSetInformationFlag(u16 id, bool flag) {
    DarkPokemon* pokemon = darkPokemonGetDarkPokemon(id);
    if (pokemon) pokemon->setInformation(flag);
}

u16 darkPokemonBiosGetTemotiDarkWaza(u16 id, u16 slot) {
    DeckDarkPokemon* entry = (DeckDarkPokemon*)deckGetDeckDarkPokemon(id);
    if (entry) return entry->getDarkWaza(slot);
    return 0;
}

u8 darkPokemonBiosGetLevel(u16 id) {
    DeckDarkPokemon* entry = (DeckDarkPokemon*)deckGetDeckDarkPokemon(id);
    if (entry) return entry->getPlayerLevel();
    return 0;
}

u8 darkPokemonBiosGetHokakuritu(u16 id) {
    DeckDarkPokemon* entry = (DeckDarkPokemon*)deckGetDeckDarkPokemon(id);
    if (entry) return entry->getSnatchRatio();
    return 0;
}

u16 darkPokemonBiosGetDarkPoint(u16 id) {
    return darkPokemonBiosGetInitDarkPoint(id);
}

u16 darkPokemonBiosGetInitDarkPoint(u16 id) {
    DeckDarkPokemon* entry = (DeckDarkPokemon*)deckGetDeckDarkPokemon(id);
    if (entry) return entry->getInitDarkPoint();
    return 0;
}
}
#pragma force_active reset
