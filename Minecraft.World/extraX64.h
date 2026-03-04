#pragma once

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <stdint.h>
#include <cfloat>
#include <vector>
#include <map>
#include <string>
#include <list>
#include <set>
#include <queue>
#include <stack>
#include <deque>
#include <functional>
#include <memory>
#include <algorithm>

using namespace std;

namespace std {
    template <typename T>
    inline size_t hash_value(const T& v) {
        return std::hash<T>()(v);
    }
}

#undef ERROR
#undef DELETE
#undef IN
#undef OUT

#define _XBOX
#define _XBOX360
#define XUSER_MAX_COUNT 4
#define MINECRAFT_NET_MAX_PLAYERS 8
#define MAX_SAVEFILENAME_LENGTH 42
#define XCONTENT_MAX_FILENAME_LENGTH 42
#define XUSER_INDEX_ANY 255
#define INVALID_XUID 0
#define MINECRAFT_NET_VERSION 1 

#define SAVE_FILE_PLATFORM_LOCAL ((ESavePlatform)0)

#define QNET_SENDDATA_LOW_PRIORITY 0
#define QNET_SENDDATA_SECONDARY 0
#define QNET_SENDDATA_RELIABLE 0
#define QNET_SENDDATA_SEQUENTIAL 0

typedef uint64_t PlayerUID;
typedef uint8_t byte;
typedef int8_t  int8;
typedef int16_t int16;
typedef int32_t int32;
typedef int64_t int64;
typedef uint8_t  uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;
typedef uint64_t __uint64;
typedef bool boolean;

#ifndef WINAPI
#define WINAPI __stdcall
#endif
typedef unsigned int UINT;

struct XSESSION_SEARCHRESULT_HEADER { int dummy; };
struct XNQOS { int dummy; };
struct XOVERLAPPED : OVERLAPPED {};
typedef void* HXUIOBJ;

struct XMEMCODEC_PARAMETERS_LZX { int Flags; int WindowSize; int CompressionPartitionSize; };
typedef void* XMEMCOMPRESSION_CONTEXT;
typedef void* XMEMDECOMPRESSION_CONTEXT;

struct XRNM_SEND_BUFFER { int dummy; };

class IQNetPlayer {};
typedef uint64_t SessionID;
namespace Quazal { typedef uint64_t SessionID; }
namespace qnet { class IQNetPlayer {}; }
struct FriendSessionInfo;
struct INVITE_INFO;

namespace C4JStorage {
    typedef int eGlobalStorage;
    typedef int eTMS_FILETYPEVAL;
    typedef int EMessageResult;
    typedef int ESavingMessage;
    typedef int ETMSStatus;
    typedef void* PTMSPP_FILEDATA;
    typedef void* PTMSPP_FILE_LIST;
    struct DLC_TMS_DETAILS { int dummy; };
    struct DLC_FILE_PARAM { int dummy; };
    struct DLC_FILE_DETAILS { int dummy; };
    static const int eTMS_FILETYPEVAL_WORLD = 1;
    static const int eGlobalStorage_Local = 0;
    enum ESaveGame_State { ESaveGame_Idle = 0 };
}

class C4JStorageManager {
public:
    int GetSaveSize() { return 0; }
    void GetSaveData(void* p, unsigned int* s) { *s = 0; }
    void* AllocateSaveData(unsigned int s) { return malloc(s); }
    bool GetSaveUniqueNumber(int* p) { return true; }
    void SetSaveImages(void*, int, void*, int, void*, int) {}
    void SaveSaveData(int(*)(void*, bool), void*) {}
    int GetSubfileCount() { return 0; }
    void GetSubfileDetails(int, unsigned int*, unsigned char**, unsigned int*) {}
    int AddSubfile(unsigned int) { return 0; }
    void UpdateSubfile(int, unsigned char*, unsigned int) {}
    void SaveSubfiles(int(*)(void*, bool), void*) {}
    int GetSaveState() { return 0; }
    bool GetSaveDisabled() { return false; }
    void ResetSubfiles() {}
    void SetSaveData(void*, unsigned int) {}
    void FreeSaveData() {}
};
extern C4JStorageManager StorageManager;

template <typename T>
class XLockFreeStack {
public:
    std::stack<T*> internal_stack;
    void Initialize() {}
    void Push(T* item) { internal_stack.push(item); }
    T* Pop() {
        if (internal_stack.empty()) return nullptr;
        T* item = internal_stack.top();
        internal_stack.pop();
        return item;
    }
};

template <typename T>
class XLockFreeQueue {
public:
    std::queue<T*> internal_queue;
    void Initialize() {}
    void Push(T* item) { internal_queue.push(item); }
    T* Pop() {
        if (internal_queue.empty()) return nullptr;
        T* item = internal_queue.front();
        internal_queue.pop();
        return item;
    }
};

namespace C_4JProfile { struct PROFILESETTINGS { int dummy; }; }
enum ESen_FriendOrMatch { ESen_FOM_1 };
enum ESen_LevelExitStatus { ESen_LES_1 };
enum ESen_MediaDestination { ESen_MD_1 };
enum ESen_UpsellID { ESen_UID_1 };
enum ETelemetryChallenges { ESen_TC_1 };
enum ESen_CompeteOrCoop { ESen_COC_1 };
enum ESen_MediaType { ESen_MT_1 };
enum ESen_UpsellOutcome { ESen_UO_1 };
enum eUpsellResponse { ESen_UR_1 };
enum eUpsellType { ESen_UT_1 };

#define XC_LANGUAGE_JAPANESE 1
#define XC_LANGUAGE_TCHINESE 2
#define XC_LANGUAGE_KOREAN 3
inline int XGetLanguage() { return 0; }

struct SIGNIN_INFO { bool bIsSignedIn; int userIndex; };
struct XUSER_SIGNIN_INFO { int dummy; };
struct XSOCIAL_PREVIEWIMAGE { int Pitch; int Width; int Height; int Format; void* pBytes; };

class CProfileManagerStub {
public:
    inline int GetPrimaryPad() { return 0; }
    inline void GetXUID(int pad, PlayerUID* puid, bool flag) {}
};
extern CProfileManagerStub ProfileManager;

// TRUCO AVANZADO C++: Este proxy engaña al compilador para que convierta nulos a cualquier puntero automáticamente.
// --- TIPOS DEL CLIENTE Y RENDER ---
typedef int32_t S32;
#define RADLINK
typedef int TEXTURE_FORMAT;

// --- TRUCO AVANZADO C++ MEJORADO ---
struct AnyPtr {
    void* ptr;
    AnyPtr(void* p = nullptr) : ptr(p) {}

    // Auto-conversión a cualquier puntero
    template<typename T> operator T* () const { return (T*)ptr; }

    // Operadores de comparación para evitar el error C2678
    bool operator==(const AnyPtr& o) const { return ptr == o.ptr; }
    bool operator!=(const AnyPtr& o) const { return ptr != o.ptr; }
    bool operator==(decltype(nullptr)) const { return ptr == nullptr; }
    bool operator!=(decltype(nullptr)) const { return ptr != nullptr; }
    bool operator==(int val) const { return ptr == (void*)(uintptr_t)val; }
    bool operator!=(int val) const { return ptr != (void*)(uintptr_t)val; }
};

class LevelGenerationOptions;

class CConsoleMinecraftApp {
public:
    void DebugPrintf(const char* fmt, ...) {}
    int GetGameSettings(int a, int b) { return 0; }
    int GetGameSettings(int a) { return 0; }
    LevelGenerationOptions* getLevelGenerationOptions() { return nullptr; }
    unsigned long long getAppTime() { return 0; }
    void FatalLoadError(...) {}
    bool DebugSettingsOn() { return false; }
    int GetGameSettingsDebugMask(int pad) { return 0; }
    void AddTerrainFeaturePosition(...) {}
    void processSchematics(...) {}
    bool GetResetNether() { return false; }
    int GetGameHostOption(int a) { return 0; }
    std::wstring getSkinPathFromId(int id) { return L""; }

    int GetAnimOverrideBitmask(DWORD pad) { return 0; }
    void* GetAdditionalModelParts(DWORD pad) { return nullptr; }

    template<typename T>
    void SetAdditionalSkinBoxes(DWORD pad, T boxes) {}

    void SetAnimOverrideBitmask(DWORD pad, unsigned int mask) {}
    void SetUniqueMapName(const wchar_t* n) {}
    int CreateImageTextData(BYTE* a, __int64 b, bool c, int d, int e) { return 0; }
    bool GetWriteSavesToFolderEnabled() { return false; }

    void* GetMojangDataForXuid(PlayerUID xuid) { return nullptr; }
    bool DefaultCapeExists() { return false; }
    std::vector<std::wstring> vSkinNames;
    bool isXuidNotch(PlayerUID xuid) { return false; }
    bool IsFileInMemoryTextures(const std::wstring& p) { return false; }
    void* m_dlcManager;
    std::wstring GetString(int id) { return L""; }
    std::wstring GetHTMLColour(int id) { return L""; }
    bool GetMobsDontAttackEnabled() { return false; }

    void AddCreditText(...) {}
    void* GetStringTable(...) { return nullptr; }
    int getArchiveFileSize(...) { return 0; }
    void* getArchiveFile(...) { return nullptr; }
    void AddMemoryTextureFile(...) {}
    int GetDLCFullOfferIDForSkinID(...) { return 0; }
    void* GetTerrainFeaturePosition(...) { return nullptr; }
};
extern CConsoleMinecraftApp app;

#define PIXBeginNamedEvent(...)
#define PIXEndNamedEvent(...)
#define PIXAddNamedCounter(...)
#define XMemCpy memcpy
#define XMemCompress(...) 0
#define XMemDecompress(...) 0
#define XMemCreateCompressionContext(...) 0
#define XMemCreateDecompressionContext(...) 0
#define XMemDestroyCompressionContext(...)
#define XMemDestroyDecompressionContext(...)
#define XMEMCODEC_LZX 0
#define XSetThreadProcessor(...)

inline void* XPhysicalAlloc(size_t size, ULONG_PTR addr, ULONG_PTR align, DWORD prot) { return malloc(size); }
inline void* XPhysicalAlloc(size_t size, ULONG_PTR addr, ULONG_PTR align, DWORD prot, int flags) { return malloc(size); }
inline void XPhysicalFree(void* ptr) { free(ptr); }
inline void* XMemSet(void* ptr, int val, size_t size) { return memset(ptr, val, size); }
inline void* XMemSet128(void* ptr, int val, size_t size) { return memset(ptr, val, size); }

namespace C4JRender {
    enum TEXTURE_FORMAT {
        eTextureFormat_A8R8G8B8 = 0,
        TEXTURE_FORMAT_RxGyBzAw = 1
    };
    typedef TEXTURE_FORMAT eTextureFormat;
}

#define IDS_MAX_BOATS 0
#define IDS_TILE_BREWINGSTAND 0
#define IDS_CHEST_LARGE 0
#define IDS_TILE_CHEST 0
#define IDS_TILE_CLOTH_BLACK 0
#define IDS_TILE_CLOTH_RED 0
#define IDS_TILE_CLOTH_GREEN 0
#define IDS_TILE_CLOTH_BROWN 0
#define IDS_TILE_CLOTH_BLUE 0
#define IDS_TILE_CLOTH_PURPLE 0
#define IDS_TILE_CLOTH_CYAN 0
#define IDS_TILE_CLOTH_SILVER 0
#define IDS_TILE_CLOTH_GRAY 0
#define IDS_TILE_CLOTH_PINK 0
#define IDS_TILE_CLOTH_LIME 0
#define IDS_TILE_CLOTH_YELLOW 0
#define IDS_TILE_CLOTH_LIGHT_BLUE 0
#define IDS_TILE_CLOTH_MAGENTA 0
#define IDS_TILE_CLOTH_ORANGE 0
#define IDS_TILE_CLOTH_WHITE 0
#define IDS_TILE_CARPET_BLACK 0
#define IDS_TILE_CARPET_RED 0
#define IDS_TILE_CARPET_GREEN 0
#define IDS_TILE_CARPET_BROWN 0
#define IDS_TILE_CARPET_BLUE 0
#define IDS_TILE_CARPET_PURPLE 0
#define IDS_TILE_CARPET_CYAN 0
#define IDS_TILE_CARPET_SILVER 0
#define IDS_TILE_CARPET_GRAY 0
#define IDS_TILE_CARPET_PINK 0
#define IDS_TILE_CARPET_LIME 0
#define IDS_TILE_CARPET_YELLOW 0
#define IDS_TILE_CARPET_LIGHT_BLUE 0
#define IDS_TILE_CARPET_MAGENTA 0
#define IDS_TILE_CARPET_ORANGE 0
#define IDS_TILE_CARPET_WHITE 0
#define IDS_ITEM_CHARCOAL 0
#define IDS_ITEM_COAL 0
#define IDS_ENCHANTMENT_DAMAGE_ALL 0
#define IDS_ENCHANTMENT_DAMAGE_UNDEAD 0
#define IDS_ENCHANTMENT_DAMAGE_ARTHROPODS 0
#define IDS_ENCHANTMENT_DURABILITY 0
#define IDS_ENCHANTMENT_DIGGING 0
#define IDS_ENCHANTMENT_KNOCKBACK 0
#define IDS_ENCHANTMENT_LOOT_BONUS 0
#define IDS_ENCHANTMENT_LOOT_BONUS_DIGGER 0
#define IDS_ENCHANTMENT_OXYGEN 0
#define IDS_ENCHANTMENT_PROTECT_ALL 0
#define IDS_ENCHANTMENT_PROTECT_FIRE 0
#define IDS_ENCHANTMENT_PROTECT_FALL 0
#define IDS_ENCHANTMENT_PROTECT_EXPLOSION 0
#define IDS_ENCHANTMENT_PROTECT_PROJECTILE 0
#define IDS_ENCHANTMENT_ARROW_DAMAGE 0
#define IDS_ENCHANTMENT_ARROW_FIRE 0
#define IDS_ENCHANTMENT_ARROW_INFINITE 0
#define IDS_ENCHANTMENT_ARROW_KNOCKBACK 0
#define IDS_TILE_ENDERCHEST 0
#define IDS_TILE_DISPENSER 0
#define IDS_GAME_MODE_CHANGED 0
#define IDS_TILE_BED_NOT_VALID 0
#define IDS_TILE_BED_OCCUPIED 0
#define IDS_TILE_BED_PLAYERSLEEP 0
#define IDS_TILE_BED_NO_SLEEP 0
#define IDS_TILE_BED_NOTSAFE 0
#define IDS_PROGRESS_NEW_WORLD_SEED 0
#define IDS_INVENTORY 0
#define IDS_ITEM_SWORD_WOOD 0
#define IDS_DESC_SWORD 0
#define IDS_ITEM_SWORD_STONE 0
#define IDS_ITEM_SWORD_IRON 0
#define IDS_ITEM_SWORD_DIAMOND 0
#define IDS_ITEM_SWORD_GOLD 0
#define IDS_ITEM_SHOVEL_WOOD 0
#define IDS_DESC_SHOVEL 0
#define IDS_ITEM_SHOVEL_STONE 0
#define IDS_ITEM_SHOVEL_IRON 0
#define IDS_ITEM_SHOVEL_DIAMOND 0
#define IDS_ITEM_SHOVEL_GOLD 0
#define IDS_ITEM_PICKAXE_WOOD 0
#define IDS_DESC_PICKAXE 0
#define IDS_ITEM_PICKAXE_STONE 0
#define IDS_ITEM_PICKAXE_IRON 0
#define IDS_ITEM_PICKAXE_DIAMOND 0
#define IDS_ITEM_PICKAXE_GOLD 0
#define IDS_ITEM_HATCHET_WOOD 0
#define IDS_DESC_HATCHET 0
#define IDS_ITEM_HATCHET_STONE 0
#define IDS_ITEM_HATCHET_IRON 0
#define IDS_ITEM_HATCHET_DIAMOND 0
#define IDS_ITEM_HATCHET_GOLD 0
#define IDS_ITEM_HOE_WOOD 0
#define IDS_DESC_HOE 0
#define IDS_ITEM_HOE_STONE 0
#define IDS_ITEM_HOE_IRON 0
#define IDS_ITEM_HOE_DIAMOND 0
#define IDS_ITEM_HOE_GOLD 0
#define IDS_ITEM_DOOR_WOOD 0
#define IDS_DESC_DOOR_WOOD 0
#define IDS_ITEM_DOOR_IRON 0
#define IDS_DESC_DOOR_IRON 0
#define IDS_ITEM_HELMET_CLOTH 0
#define IDS_DESC_HELMET_LEATHER 0
#define IDS_ITEM_HELMET_IRON 0
#define IDS_DESC_HELMET_IRON 0
#define IDS_ITEM_HELMET_DIAMOND 0
#define IDS_DESC_HELMET_DIAMOND 0
#define IDS_ITEM_HELMET_GOLD 0
#define IDS_DESC_HELMET_GOLD 0
#define IDS_ITEM_CHESTPLATE_CLOTH 0
#define IDS_DESC_CHESTPLATE_LEATHER 0
#define IDS_ITEM_CHESTPLATE_IRON 0
#define IDS_DESC_CHESTPLATE_IRON 0
#define IDS_ITEM_CHESTPLATE_DIAMOND 0
#define IDS_DESC_CHESTPLATE_DIAMOND 0
#define IDS_ITEM_CHESTPLATE_GOLD 0
#define IDS_DESC_CHESTPLATE_GOLD 0
#define IDS_ITEM_LEGGINGS_CLOTH 0
#define IDS_DESC_LEGGINGS_LEATHER 0
#define IDS_ITEM_LEGGINGS_IRON 0
#define IDS_DESC_LEGGINGS_IRON 0
#define IDS_ITEM_LEGGINGS_DIAMOND 0
#define IDS_DESC_LEGGINGS_DIAMOND 0
#define IDS_ITEM_LEGGINGS_GOLD 0
#define IDS_DESC_LEGGINGS_GOLD 0
#define IDS_ITEM_HELMET_CHAIN 0
#define IDS_DESC_HELMET_CHAIN 0
#define IDS_ITEM_CHESTPLATE_CHAIN 0
#define IDS_DESC_CHESTPLATE_CHAIN 0
#define IDS_ITEM_LEGGINGS_CHAIN 0
#define IDS_DESC_LEGGINGS_CHAIN 0
#define IDS_ITEM_BOOTS_CHAIN 0
#define IDS_DESC_BOOTS_CHAIN 0
#define IDS_ITEM_BOOTS_CLOTH 0
#define IDS_DESC_BOOTS_LEATHER 0
#define IDS_ITEM_BOOTS_IRON 0
#define IDS_DESC_BOOTS_IRON 0
#define IDS_ITEM_BOOTS_DIAMOND 0
#define IDS_DESC_BOOTS_DIAMOND 0
#define IDS_ITEM_BOOTS_GOLD 0
#define IDS_DESC_BOOTS_GOLD 0
#define IDS_ITEM_INGOT_IRON 0
#define IDS_DESC_INGOT 0
#define IDS_ITEM_INGOT_GOLD 0
#define IDS_ITEM_BUCKET 0
#define IDS_DESC_BUCKET 0
#define IDS_ITEM_BOWL 0
#define IDS_POTION_MOVESPEED 0
#define IDS_POTION_MOVESPEED_POSTFIX 0
#define IDS_POTION_MOVESLOWDOWN 0
#define IDS_POTION_MOVESLOWDOWN_POSTFIX 0
#define IDS_POTION_DIGSPEED 0
#define IDS_POTION_DIGSPEED_POSTFIX 0
#define IDS_POTION_DIGSLOWDOWN 0
#define IDS_POTION_DIGSLOWDOWN_POSTFIX 0
#define IDS_POTION_DAMAGEBOOST 0
#define IDS_POTION_DAMAGEBOOST_POSTFIX 0
#define IDS_POTION_HEAL 0
#define IDS_POTION_HEAL_POSTFIX 0
#define IDS_POTION_HARM 0
#define IDS_POTION_HARM_POSTFIX 0
#define IDS_POTION_JUMP 0
#define IDS_POTION_JUMP_POSTFIX 0
#define IDS_POTION_CONFUSION 0
#define IDS_POTION_CONFUSION_POSTFIX 0
#define IDS_POTION_REGENERATION 0
#define IDS_POTION_REGENERATION_POSTFIX 0
#define IDS_POTION_RESISTANCE 0
#define IDS_POTION_RESISTANCE_POSTFIX 0
#define IDS_POTION_FIRERESISTANCE 0
#define IDS_POTION_FIRERESISTANCE_POSTFIX 0
#define IDS_POTION_WATERBREATHING 0
#define IDS_POTION_WATERBREATHING_POSTFIX 0
#define IDS_POTION_INVISIBILITY 0
#define IDS_POTION_INVISIBILITY_POSTFIX 0
#define IDS_POTION_BLINDNESS 0
#define IDS_POTION_BLINDNESS_POSTFIX 0
#define IDS_POTION_NIGHTVISION 0
#define IDS_POTION_NIGHTVISION_POSTFIX 0
#define IDS_POTION_HUNGER 0
#define IDS_POTION_HUNGER_POSTFIX 0
#define IDS_POTION_WEAKNESS 0
#define IDS_POTION_WEAKNESS_POSTFIX 0
#define IDS_POTION_POISON 0
#define IDS_POTION_POISON_POSTFIX 0
#define IDS_POTION_PREFIX_MUNDANE 0
#define IDS_POTION_PREFIX_UNINTERESTING 0
#define IDS_POTION_PREFIX_BLAND 0
#define IDS_POTION_PREFIX_CLEAR 0
#define IDS_POTION_PREFIX_MILKY 0
#define IDS_POTION_PREFIX_DIFFUSE 0
#define IDS_POTION_PREFIX_ARTLESS 0
#define IDS_POTION_PREFIX_THIN 0
#define IDS_POTION_PREFIX_AWKWARD 0
#define IDS_POTION_PREFIX_FLAT 0
#define IDS_POTION_PREFIX_BULKY 0
#define IDS_POTION_PREFIX_BUNGLING 0
#define IDS_POTION_PREFIX_BUTTERED 0
#define IDS_POTION_PREFIX_SMOOTH 0
#define IDS_POTION_PREFIX_SUAVE 0
#define IDS_POTION_PREFIX_DEBONAIR 0
#define IDS_POTION_PREFIX_THICK 0
#define IDS_POTION_PREFIX_ELEGANT 0
#define IDS_POTION_PREFIX_FANCY 0
#define IDS_POTION_PREFIX_CHARMING 0
#define IDS_POTION_PREFIX_DASHING 0
#define IDS_POTION_PREFIX_REFINED 0
#define IDS_POTION_PREFIX_CORDIAL 0
#define IDS_POTION_PREFIX_SPARKLING 0
#define IDS_POTION_PREFIX_POTENT 0
#define IDS_POTION_PREFIX_FOUL 0
#define IDS_POTION_PREFIX_ODORLESS 0
#define IDS_POTION_PREFIX_RANK 0
#define IDS_POTION_PREFIX_HARSH 0
#define IDS_POTION_PREFIX_ACRID 0
#define IDS_POTION_PREFIX_GROSS 0
#define IDS_POTION_PREFIX_STINKY 0
#define IDS_ITEM_WATER_BOTTLE 0
#define IDS_POTION_PREFIX_GRENADE 0
#define IDS_POTION_POTENCY_1 0
#define IDS_POTION_POTENCY_2 0
#define IDS_POTION_POTENCY_3 0
#define IDS_POTION_POTENCY_0 0
#define IDS_POTION_EMPTY 0
#define IDS_POTION_DESC_WATER_BOTTLE 0
#define IDS_POTION_DESC_REGENERATION 0
#define IDS_POTION_DESC_MOVESPEED 0
#define IDS_POTION_DESC_FIRERESISTANCE 0
#define IDS_POTION_DESC_HEAL 0
#define IDS_POTION_DESC_NIGHTVISION 0
#define IDS_POTION_DESC_INVISIBILITY 0
#define IDS_POTION_DESC_WEAKNESS 0
#define IDS_POTION_DESC_DAMAGEBOOST 0
#define IDS_POTION_DESC_MOVESLOWDOWN 0
#define IDS_POTION_DESC_POISON 0
#define IDS_POTION_DESC_HARM 0
#define IDS_POTION_DESC_EMPTY 0
#define IDS_ENCHANTMENT_LEVEL_1 0
#define IDS_ENCHANTMENT_LEVEL_2 0
#define IDS_ENCHANTMENT_LEVEL_3 0
#define IDS_ENCHANTMENT_LEVEL_4 0
#define IDS_ENCHANTMENT_LEVEL_5 0
#define IDS_ENCHANTMENT_LEVEL_6 0
#define IDS_ENCHANTMENT_LEVEL_7 0
#define IDS_ENCHANTMENT_LEVEL_8 0
#define IDS_ENCHANTMENT_LEVEL_9 0
#define IDS_ENCHANTMENT_LEVEL_10 0
#define IDS_CREEPER 0
#define IDS_SKELETON 0
#define IDS_SPIDER 0
#define IDS_ZOMBIE 0
#define IDS_SLIME 0
#define IDS_GHAST 0
#define IDS_PIGZOMBIE 0
#define IDS_ENDERMAN 0
#define IDS_CAVE_SPIDER 0
#define IDS_SILVERFISH 0
#define IDS_BLAZE 0
#define IDS_LAVA_SLIME 0
#define IDS_PIG 0
#define IDS_SHEEP 0
#define IDS_COW 0
#define IDS_CHICKEN 0
#define IDS_SQUID 0
#define IDS_WOLF 0
#define IDS_MUSHROOM_COW 0
#define IDS_OZELOT 0
#define IDS_VILLAGER 0
#define IDS_ENCHANTMENT_FIRE 0
#define IDS_DESC_GOLDENAPPLE 0
#define IDS_DESC_ENCHANTED_GOLDENAPPLE 0
#define IDS_MAX_HANGINGENTITIES 0
#define IDS_MAX_PIGS_SHEEP_COWS_CATS_SPAWNED 0
#define IDS_MAX_CHICKENS_SPAWNED 0
#define IDS_MAX_SQUID_SPAWNED 0
#define IDS_MAX_WOLVES_SPAWNED 0
#define IDS_MAX_MOOSHROOMS_SPAWNED 0
#define IDS_MAX_ENEMIES_SPAWNED 0
#define IDS_MAX_VILLAGERS_SPAWNED 0
#define IDS_CANT_SPAWN_IN_PEACEFUL 0
#define IDS_TILE_QUARTZ_BLOCK 0
#define IDS_TILE_QUARTZ_BLOCK_CHISELED 0
#define IDS_TILE_QUARTZ_BLOCK_LINES 0
#define IDS_MAX_CHICKENS_BRED 0
#define IDS_MAX_WOLVES_BRED 0
#define IDS_MAX_MUSHROOMCOWS_BRED 0
#define IDS_MAX_PIGS_SHEEP_COWS_CATS_BRED 0
#define IDS_TILE_ANVIL_INTACT 0
#define IDS_TILE_ANVIL_SLIGHTLYDAMAGED 0
#define IDS_TILE_ANVIL_VERYDAMAGED 0
#define IDS_DESC_DYE_BLACK 0
#define IDS_DESC_DYE_RED 0
#define IDS_DESC_DYE_GREEN 0
#define IDS_DESC_DYE_BROWN 0
#define IDS_DESC_DYE_BLUE 0
#define IDS_DESC_DYE_PURPLE 0
#define IDS_DESC_DYE_CYAN 0
#define IDS_DESC_DYE_LIGHTGRAY 0
#define IDS_DESC_DYE_GRAY 0
#define IDS_DESC_DYE_PINK 0
#define IDS_DESC_DYE_LIME 0
#define IDS_DESC_DYE_YELLOW 0
#define IDS_DESC_DYE_LIGHTBLUE 0
#define IDS_DESC_DYE_MAGENTA 0
#define IDS_DESC_DYE_ORANGE 0
#define IDS_DESC_DYE_WHITE 0
#define IDS_ENCHANT 0
#define IDS_TILE_LEAVES_OAK 0
#define IDS_TILE_LEAVES_SPRUCE 0
#define IDS_TILE_LEAVES_BIRCH 0
#define IDS_TILE_LEAVES_JUNGLE 0
#define IDS_TILE_STONE_SILVERFISH 0
#define IDS_TILE_STONE_SILVERFISH_COBBLESTONE 0
#define IDS_TILE_STONE_SILVERFISH_STONE_BRICK 0
#define IDS_TILE_STONESLAB_STONE 0
#define IDS_TILE_STONESLAB_SAND 0
#define IDS_TILE_STONESLAB_WOOD 0
#define IDS_TILE_STONESLAB_COBBLE 0
#define IDS_TILE_STONESLAB_BRICK 0
#define IDS_TILE_STONESLAB_SMOOTHBRICK 0
#define IDS_TILE_STONESLAB_NETHERBRICK 0
#define IDS_TILE_STONESLAB_QUARTZ 0
#define IDS_TILE_SHRUB 0
#define IDS_TILE_GRASS 0
#define IDS_TILE_FERN 0
#define IDS_ENCHANTMENT_THORNS 0
#define IDS_TILE_RAIL 0
#define IDS_DESC_RAIL 0
#define IDS_TILE_GOLDEN_RAIL 0
#define IDS_DESC_POWEREDRAIL 0
#define IDS_TILE_DETECTOR_RAIL 0
#define IDS_DESC_DETECTORRAIL 0
#define IDS_TILE_BLOCK_GOLD 0
#define IDS_DESC_BLOCK_GOLD 0
#define IDS_TILE_BLOCK_IRON 0
#define IDS_DESC_BLOCK_IRON 0
#define IDS_TILE_BLOCK_LAPIS 0
#define IDS_DESC_BLOCK_LAPIS 0
#define IDS_TILE_MUSIC_BLOCK 0
#define IDS_DESC_NOTEBLOCK 0
#define IDS_TILE_BLOCK_DIAMOND 0
#define IDS_DESC_BLOCK_DIAMOND 0
#define IDS_TILE_ORE_GOLD 0
#define IDS_DESC_ORE_GOLD 0
#define IDS_TILE_ORE_IRON 0
#define IDS_DESC_ORE_IRON 0
#define IDS_TILE_ORE_COAL 0
#define IDS_DESC_ORE_COAL 0
#define IDS_TILE_ORE_LAPIS 0
#define IDS_DESC_ORE_LAPIS 0
#define IDS_TILE_ORE_DIAMOND 0
#define IDS_DESC_ORE_DIAMOND 0
#define IDS_TILE_STONE 0
#define IDS_DESC_STONE 0
#define IDS_TILE_DIRT 0
#define IDS_DESC_DIRT 0
#define IDS_TILE_SAPLING 0
#define IDS_DESC_SAPLING 0
#define IDS_TILE_BEDROCK 0
#define IDS_DESC_BEDROCK 0
#define IDS_TILE_WATER 0
#define IDS_DESC_WATER 0
#define IDS_TILE_LAVA 0
#define IDS_DESC_LAVA 0
#define IDS_TILE_SAND 0
#define IDS_DESC_SAND 0
#define IDS_TILE_GRAVEL 0
#define IDS_DESC_GRAVEL 0
#define IDS_TILE_LOG 0
#define IDS_DESC_LOG 0
#define IDS_TILE_LEAVES 0
#define IDS_DESC_LEAVES 0
#define IDS_TILE_SPONGE 0
#define IDS_DESC_SPONGE 0
#define IDS_TILE_GLASS 0
#define IDS_DESC_GLASS 0
#define IDS_TILE_OAKWOOD_PLANKS 0
#define IDS_DESC_WOODENPLANKS 0
#define IDS_TILE_SANDSTONE 0
#define IDS_DESC_SANDSTONE 0
#define IDS_TILE_STONE_BRICK 0
#define IDS_DESC_STONE_BRICK 0
#define IDS_TILE_BRICK 0
#define IDS_DESC_BRICK 0
#define IDS_TILE_CLAY 0
#define IDS_DESC_CLAY_TILE 0
#define IDS_TILE_SNOW 0
#define IDS_DESC_SNOW 0
#define IDS_TILE_TORCH 0
#define IDS_DESC_TORCH 0
#define IDS_TILE_LIT_PUMPKIN 0
#define IDS_DESC_JACKOLANTERN 0
#define IDS_TILE_LIGHT_GEM 0
#define IDS_DESC_GLOWSTONE 0
#define IDS_TILE_TRAPDOOR 0
#define IDS_DESC_TRAPDOOR 0
#define IDS_TILE_PISTON_STICK_BASE 0
#define IDS_DESC_STICKY_PISTON 0
#define IDS_TILE_WEB 0
#define IDS_DESC_WEB 0
#define IDS_TILE_TALL_GRASS 0
#define IDS_DESC_TALL_GRASS 0
#define IDS_TILE_DEAD_BUSH 0
#define IDS_DESC_DEAD_BUSH 0
#define IDS_TILE_PISTON_BASE 0
#define IDS_DESC_PISTON 0
#define IDS_TILE_CLOTH 0
#define IDS_DESC_WOOL 0
#define IDS_TILE_PRESSURE_PLATE 0
#define IDS_DESC_PRESSUREPLATE 0
#define IDS_TILE_FLOWER 0
#define IDS_DESC_FLOWER 0
#define IDS_TILE_ROSE 0
#define IDS_TILE_LOG_OAK 0
#define IDS_TILE_LOG_SPRUCE 0
#define IDS_TILE_LOG_BIRCH 0
#define IDS_TILE_LOG_JUNGLE 0
#define IDS_ENCHANTMENT_UNTOUCHING 0
#define IDS_VILLAGER_FARMER 0
#define IDS_VILLAGER_LIBRARIAN 0
#define IDS_VILLAGER_PRIEST 0
#define IDS_VILLAGER_SMITH 0
#define IDS_VILLAGER_BUTCHER 0
#define IDS_ENCHANTMENT_WATER_WORKER 0
#define IDS_TILE_COBBLESTONE_WALL 0
#define IDS_TILE_COBBLESTONE_WALL_MOSSY 0
#define IDS_TILE_STONE_BRICK_SMOOTH 0
#define IDS_TILE_STONE_BRICK_SMOOTH_MOSSY 0
#define IDS_TILE_STONE_BRICK_SMOOTH_CRACKED 0
#define IDS_TILE_STONE_BRICK_SMOOTH_CHISELED 0
#define IDS_TILE_SANDSTONE_CHISELED 0
#define IDS_TILE_SANDSTONE_SMOOTH 0
#define IDS_TILE_SAPLING_OAK 0
#define IDS_TILE_SAPLING_SPRUCE 0
#define IDS_TILE_SAPLING_BIRCH 0
#define IDS_TILE_SAPLING_JUNGLE 0
#define IDS_ITEM_SKULL_SKELETON 0
#define IDS_ITEM_SKULL_WITHER 0
#define IDS_ITEM_SKULL_ZOMBIE 0
#define IDS_ITEM_SKULL_CHARACTER 0
#define IDS_ITEM_SKULL_CREEPER 0
#define IDS_TILE_STONESLAB_OAK 0
#define IDS_TILE_STONESLAB_SPRUCE 0
#define IDS_TILE_STONESLAB_BIRCH 0
#define IDS_TILE_STONESLAB_JUNGLE 0
#define IDS_TILE_OAKWOOD_PLANKS 0
#define IDS_TILE_SPRUCEWOOD_PLANKS 0
#define IDS_TILE_BIRCHWOOD_PLANKS 0
#define IDS_TILE_JUNGLE_PLANKS 0
#define IDS_REPAIR_AND_NAME 0
#define IDS_CONFIRM_OK 0
#define IDS_CORRUPT_DLC_TITLE 0
#define IDS_CORRUPT_DLC 0
#define IDS_CORRUPT_DLC_MULTIPLE 0
#define CURRENT_DLC_VERSION_NUM 1

const int COLOR_DESCS[] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };
const int CARPET_COLOR_DESCS[] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };
const int COLOR_USE_DESCS[] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };
const int DEFAULT_APPEARANCES[] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };
const int ANVIL_NAMES[] = { 0,0,0 };
const wchar_t* const EVENT_LANGUAGE_ID[] = { L"", L"", L"", L"", L"" };
const int LEAF_NAMES[] = { 0,0,0,0 };
const int NAMES[] = { 0,0,0,0,0 };
const int SMOOTH_STONE_BRICK_NAMES[] = { 0,0,0,0 };
const int SLAB_NAMES[] = { 0,0,0,0,0,0,0,0 };
const int TALL_GRASS_TILE_NAMES[] = { 0,0,0 };
const int STONE_MONSTER_NAMES[] = { 0,0,0 };
const int COBBLE_NAMES[] = { 0,0 };
const int SAPLING_NAMES[] = { 0,0,0,0 };
const int TREE_NAMES[] = { 0,0,0,0 };
const int WOOD_NAMES[] = { 0,0,0,0 };
const int names[] = { 0,0,0 };

struct STRING_VERIFY_RESPONSE { int dummy; };