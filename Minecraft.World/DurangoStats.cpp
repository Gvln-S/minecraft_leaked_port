#include "stdafx.h"
#include "ItemStat.h"
#include "Achievement.h"
#include "Achievements.h"
#include "DamageSource.h"
#include "Player.h"
#include "ItemInstance.h"
#include "Tile.h"
#include "Item.h"
#include "Level.h"
#include "..\Minecraft.Client\Minecraft.h"
#include "LevelData.h"
#include "LevelSettings.h"
#include "..\Minecraft.Client\LocalPlayer.h"
#include "..\Minecraft.Client\MultiPlayerLocalPlayer.h"
#include "EntityIO.h"
#include "DurangoStats.h"

// --- STUBS DE EVENTOS VACÍOS PARA PC ---

string DsItemEvent::nameMethods[] = { "NONE", "itemPickedUp", "itemCrafted", "itemTakenFromChest", "itemTakenFromEnderchest", "itemBought", "itemSmithed", "blockMined", "blockPlaced", "MAX" };
DsItemEvent::DsItemEvent(int id, const wstring& name) : Stat(id, name) {}
bool DsItemEvent::onLeaderboard(ELeaderboardId leaderboard, eAcquisitionMethod methodId, Param* param) { return false; }
int DsItemEvent::mergeIds(int itemId) { return itemId; }
void DsItemEvent::handleParamBlob(shared_ptr<LocalPlayer> player, byteArray paramBlob) {}
byteArray DsItemEvent::createParamBlob(eAcquisitionMethod eMethod, int itemId, int itemAux, int itemCount) { byteArray b; b.length = 0; return b; }

DsMobKilled::DsMobKilled(int id, const wstring& name) : Stat(id, name) {}
void DsMobKilled::handleParamBlob(shared_ptr<LocalPlayer> player, byteArray paramBlob) {}
byteArray DsMobKilled::createParamBlob(shared_ptr<Player> player, shared_ptr<Mob> mob, DamageSource* dmgSrc) { byteArray b; b.length = 0; return b; }

string DsMobInteract::nameInteract[] = { "unknownMobInteraction", "mobBred", "mobTamed", "mobCured", "mobCrafted", "mobSheared" };
DsMobInteract::DsMobInteract(int id, const wstring& name) : Stat(id, name) {}
void DsMobInteract::handleParamBlob(shared_ptr<LocalPlayer> player, byteArray paramBlob) {}
byteArray DsMobInteract::createParamBlob(eInteract interactionId, int entityId) { byteArray b; b.length = 0; return b; }

string DsTravel::nameMethods[eMethod_MAX] = { "Walk", "Swim", "Fall", "Climb", "Cart", "Boat", "Pig", "Time" };
unsigned int DsTravel::CACHE_SIZES[eMethod_MAX] = { 40, 20, 0, 10, 70, 70, 10, 20 * 60 * 5 };
DsTravel::DsTravel(int id, const wstring& name) : Stat(id, name) {}
void DsTravel::handleParamBlob(shared_ptr<LocalPlayer> player, byteArray paramBlob) {}
byteArray DsTravel::createParamBlob(eMethod method, int distance) { byteArray b; b.length = 0; return b; }
int DsTravel::cache(int iPad, Param& param) { return 0; }
void DsTravel::flush(shared_ptr<LocalPlayer> player) {}
void DsTravel::write(shared_ptr<LocalPlayer> player, eMethod method, int distance) {}

DsItemUsed::DsItemUsed(int id, const wstring& name) : Stat(id, name) {}
void DsItemUsed::handleParamBlob(shared_ptr<LocalPlayer> player, byteArray paramBlob) {}
byteArray DsItemUsed::createParamBlob(int itemId, int aux, int count, int health, int hunger) { byteArray b; b.length = 0; return b; }

DsAchievement::DsAchievement(int id, const wstring& name) : Stat(id, name) {}
void DsAchievement::handleParamBlob(shared_ptr<LocalPlayer> player, byteArray paramBlob) {}
byteArray DsAchievement::createSmallParamBlob(eAward award) { byteArray b; b.length = 0; return b; }
byteArray DsAchievement::createLargeParamBlob(eAward award, int count) { byteArray b; b.length = 0; return b; }

DsChangedDimension::DsChangedDimension(int id, const wstring& name) : Stat(id, name) {}
void DsChangedDimension::handleParamBlob(shared_ptr<LocalPlayer> player, byteArray paramBlob) {}
byteArray DsChangedDimension::createParamBlob(int fromDimId, int toDimId) { byteArray b; b.length = 0; return b; }

DsEnteredBiome::DsEnteredBiome(int id, const wstring& name) : Stat(id, name) {}
void DsEnteredBiome::handleParamBlob(shared_ptr<LocalPlayer> player, byteArray paramBlob) {}
byteArray DsEnteredBiome::createParamBlob(int biomeId) { byteArray b; b.length = 0; return b; }

DurangoStats::DurangoStats() {}
DurangoStats::~DurangoStats() {}

Stat* DurangoStats::get_stat(int i) { return NULL; }
Stat* DurangoStats::get_walkOneM() { return NULL; }
Stat* DurangoStats::get_swimOneM() { return NULL; }
Stat* DurangoStats::get_fallOneM() { return NULL; }
Stat* DurangoStats::get_climbOneM() { return NULL; }
Stat* DurangoStats::get_minecartOneM() { return NULL; }
Stat* DurangoStats::get_boatOneM() { return NULL; }
Stat* DurangoStats::get_pigOneM() { return NULL; }
Stat* DurangoStats::get_cowsMilked() { return NULL; }
Stat* DurangoStats::get_killMob() { return NULL; }
Stat* DurangoStats::get_breedEntity(eINSTANCEOF entityId) { return NULL; }
Stat* DurangoStats::get_tamedEntity(eINSTANCEOF entityId) { return NULL; }
Stat* DurangoStats::get_curedEntity(eINSTANCEOF entityId) { return NULL; }
Stat* DurangoStats::get_craftedEntity(eINSTANCEOF entityId) { return NULL; }
Stat* DurangoStats::get_shearedEntity(eINSTANCEOF entityId) { return NULL; }
Stat* DurangoStats::get_timePlayed() { return NULL; }
Stat* DurangoStats::get_blocksPlaced(int blockId) { return NULL; }
Stat* DurangoStats::get_blocksMined(int blockId) { return NULL; }
Stat* DurangoStats::get_itemsCollected(int itemId, int itemAux) { return NULL; }
Stat* DurangoStats::get_itemsCrafted(int itemId) { return NULL; }
Stat* DurangoStats::get_itemsSmelted(int itemId) { return NULL; }
Stat* DurangoStats::get_itemsUsed(int itemId) { return NULL; }
Stat* DurangoStats::get_itemsBought(int itemId) { return NULL; }
Stat* DurangoStats::get_changedDimension(int from, int to) { return NULL; }
Stat* DurangoStats::get_enteredBiome(int biomeId) { return NULL; }
Stat* DurangoStats::get_achievement(eAward achievementId) { return NULL; }

byteArray DurangoStats::getParam_walkOneM(int distance) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_swimOneM(int distance) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_fallOneM(int distance) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_climbOneM(int distance) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_minecartOneM(int distance) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_boatOneM(int distance) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_pigOneM(int distance) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_cowsMilked() { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_blocksPlaced(int blockId, int data, int count) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_blocksMined(int blockId, int data, int count) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_itemsCollected(int id, int aux, int count) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_itemsCrafted(int id, int aux, int count) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_itemsUsed(shared_ptr<Player> player, shared_ptr<ItemInstance> itm) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_itemsBought(int id, int aux, int count) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_mobKill(shared_ptr<Player> player, shared_ptr<Mob> mob, DamageSource* dmgSrc) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_breedEntity(eINSTANCEOF entityId) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_tamedEntity(eINSTANCEOF entityId) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_curedEntity(eINSTANCEOF entityId) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_craftedEntity(eINSTANCEOF entityId) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_shearedEntity(eINSTANCEOF entityId) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_time(int timediff) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_changedDimension(int from, int to) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_enteredBiome(int biomeId) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_achievement(eAward id) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_onARail(int dist) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_chestfulOfCobblestone(int count) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_overkill(int dmg) { byteArray b; b.length = 0; return b; }
byteArray DurangoStats::getParam_musicToMyEars(int recordId) { byteArray b; b.length = 0; return b; }

bool DurangoStats::binaryAchievement(eAward achievementId) { return false; }
bool DurangoStats::enhancedAchievement(eAward achievementId) { return false; }

void DurangoStats::generatePlayerSession() {}
LPCGUID DurangoStats::getPlayerSession() { return NULL; }
LPCWSTR DurangoStats::getMultiplayerCorrelationId() { return L""; }
LPCWSTR DurangoStats::getUserId(shared_ptr<LocalPlayer> player) { return L""; }
LPCWSTR DurangoStats::getUserId(int iPad) { return L""; }

void DurangoStats::playerSessionStart(PlayerUID uid, shared_ptr<Player> plr) {}
void DurangoStats::playerSessionStart(int iPad) {}
void DurangoStats::playerSessionPause(int iPad) {}
void DurangoStats::playerSessionResume(int iPad) {}
void DurangoStats::playerSessionEnd(int iPad) {}

// NOTA: Si compila con error por el símbolo '^' en setMultiplayerCorrelationId,
// coméntalo tanto aquí como en DurangoStats.h
#if 0
void DurangoStats::setMultiplayerCorrelationId(Platform::String^ mcpId) {}
#endif