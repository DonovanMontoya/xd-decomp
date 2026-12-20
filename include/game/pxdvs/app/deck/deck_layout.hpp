#ifndef GAME_PXDVS_APP_DECK_DECK_LAYOUT_HPP
#define GAME_PXDVS_APP_DECK_DECK_LAYOUT_HPP

#include <dolphin/types.h>
#include <libc/stddef.h>

struct DeckPokemonFlags {
    u8 seikaku : 5;
    u8 sex : 2;
    u8 tokusei : 1;
};

struct DeckPokemon {
    u16 pokemonId;
    u8 level;
    u8 friendLevel;
    u16 holdItem;
    u8 role;
    u8 keyPlayer;
    u8 statusRnd[6];
    u8 statusEffort[6];
    u16 waza[4];
    u8 reserved1c;
    u8 comboPartnerAll;
    DeckPokemonFlags flags;
    u8 randomSetting;

    static DeckPokemon* getDeckPokemonObj(u32 id);
    u16 getPokemonID() const;
    u8 getRandomSetting() const;
    u8 getLevel() const;
    u8 getFriendLevel() const;
    u8 getSex() const;
    u8 getSeikakuID() const;
    u8 getTokuseiFlag() const;
    u16 getHoldItem() const;
    u8 getComboPartnerAll() const;
    u8 getStatusRnd(u8 index) const;
    u8 getStatusEffort(u8 index) const;
    u16 getWazaID(u8 index) const;
    u8 getKeyPlayer() const;
    u8 getRole() const;
};
// Deck record for one Shadow Pokemon (0x18 bytes, 0x80 entries). Base pointer: _deckDarkPokemon (0x804EBB60),
// entries fetched with DeckDarkPokemon::getDeckDarkPokemonObj() / deckGetDeckDarkPokemon().
struct DeckDarkPokemon {
    u8 worth;           // 0x0
    u8 snatchRatio;     // 0x1
    u8 playerLevel;     // 0x2
    u8 flags;           // 0x3, bit 7 (0x80) = scenario Shadow Pokemon
    u32 pokemonId;      // 0x4
    u16 initDarkPoint;  // 0x8, starting heart gauge
    u16 bonusExp;       // 0xA
    u16 waza[4];        // 0xC
    u8 revers;          // 0x14
    u8 underTaker;      // 0x15
    u8 reserved16[2];   // 0x16
    static DeckDarkPokemon* getDeckDarkPokemonObj(u32);
    u16 getDeckPokemonID() const;
    u8 getWorth() const;
    u16 getDarkWaza(s8) const;
    u16 getInitDarkPoint() const;
    u8 getSnatchRatio() const;
    u8 getUnderTakerFlag() const;
    u8 getRevers() const;
    u8 getPlayerLevel() const;
    u8 isScenarioPokemon() const;
};
typedef DeckDarkPokemon DeckDarkPokemonLayout;
struct DeckTrainer {
    u16 nameStringOffset;
    u16 reserved02;
    u8 darkPokemonMask;
    u8 trainerKind;
    u16 trainerName;
    u16 trainerItem[4];
    u16 trainerPKX;
    u16 introWZX;
    u16 trainerMsg[4];
    u16 pokemonDataID[6];
    u16 aiID;
    u16 fixedActionID;
    u16 comboID[4];
    u8 comboActive[4];

    static DeckTrainer* getDeckTrainerObj(u32 index);
    u8 getComboActive(u8 index) const;
    u16 getComboID(u8 index) const;
    u16 getFixedActionID() const;
    u16 getPokemonDataID(u8 index) const;
    u16 getDarkPokemonDataID(u8 index) const;
    void setPokemonDataID(u8 index, u16 id);
};
struct DeckTrainerAILayout {
    u8 flags0;
    u8 flags1;
    u8 reserved02[2];
    u8 statusDeterm[4];
    u8 reserved08[4];
    u8 statusDetermValTotalMax;
    u8 statusDetermValTotalMin;
    u8 pokeChgRate;
    u8 itemUseRate;
    u8 hitRate;
    u8 annihilateDetermRate;
    u8 lowHPDetermRate;
    u8 lastPPDetermRate;
    u8 attrTypeID[2];
    u8 attrTypeParam[2];
    u16 wazaKindID[2];
    u8 wazaKindParam[2];
    u8 totalCorrection;
};

typedef char DeckPokemonSizeCheck[sizeof(DeckPokemon) == 0x20 ? 1 : -1];
typedef char DeckPokemonRndCheck[offsetof(DeckPokemon, statusRnd) == 0x08 ? 1 : -1];
typedef char DeckPokemonEffortCheck[offsetof(DeckPokemon, statusEffort) == 0x0E ? 1 : -1];
typedef char DeckPokemonMoveCheck[offsetof(DeckPokemon, waza) == 0x14 ? 1 : -1];
typedef char DeckPokemonFlagsCheck[offsetof(DeckPokemon, flags) == 0x1E ? 1 : -1];
typedef char DeckDarkPokemonSizeCheck[sizeof(DeckDarkPokemonLayout) == 0x18 ? 1 : -1];
typedef char DeckDarkPokemonIdCheck[offsetof(DeckDarkPokemon, pokemonId) == 0x04 ? 1 : -1];
typedef char DeckDarkPokemonPointCheck[offsetof(DeckDarkPokemon, initDarkPoint) == 0x08 ? 1 : -1];
typedef char DeckDarkPokemonMovesCheck[offsetof(DeckDarkPokemon, waza) == 0x0C ? 1 : -1];
typedef char DeckDarkPokemonFlagsCheck[offsetof(DeckDarkPokemon, revers) == 0x14 ? 1 : -1];
typedef char DeckTrainerSizeCheck[sizeof(DeckTrainer) == 0x38 ? 1 : -1];
typedef char DeckTrainerKindCheck[offsetof(DeckTrainer, trainerKind) == 0x05 ? 1 : -1];
typedef char DeckTrainerItemsCheck[offsetof(DeckTrainer, trainerItem) == 0x08 ? 1 : -1];
typedef char DeckTrainerPokemonIdsCheck[offsetof(DeckTrainer, pokemonDataID) == 0x1C ? 1 : -1];
typedef char DeckTrainerFixedActionCheck[offsetof(DeckTrainer, fixedActionID) == 0x2A ? 1 : -1];
typedef char DeckTrainerComboIdsCheck[offsetof(DeckTrainer, comboID) == 0x2C ? 1 : -1];
typedef char DeckTrainerComboActiveCheck[offsetof(DeckTrainer, comboActive) == 0x34 ? 1 : -1];
typedef char DeckTrainerAISizeCheck[sizeof(DeckTrainerAILayout) == 0x20 ? 1 : -1];
typedef char DeckTrainerAITotalsCheck[offsetof(DeckTrainerAILayout, statusDetermValTotalMax) == 0x0C ? 1 : -1];
typedef char DeckTrainerAIAttrsCheck[offsetof(DeckTrainerAILayout, attrTypeID) == 0x14 ? 1 : -1];
typedef char DeckTrainerAIMovesCheck[offsetof(DeckTrainerAILayout, wazaKindID) == 0x18 ? 1 : -1];
typedef char DeckTrainerAITotalCorrectionCheck[offsetof(DeckTrainerAILayout, totalCorrection) == 0x1E ? 1 : -1];

#endif
