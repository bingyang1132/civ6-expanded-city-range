#define CR_PLUGIN_TAG "CityRange"
#include "cr_common.h"

#define CRNG_VERSION "1.1.0"

#include "rings.h"

namespace {

constexpr uintptr_t kComputePlots = 0x447D0;
constexpr uintptr_t kGetPlotFromCenter = 0x44BA0;
constexpr uintptr_t kEditPlotFromCenter = 0x44810;
constexpr uintptr_t kCityIndexFromPlot = 0x44A90;
constexpr uintptr_t kSetConfiguration = 0x469D0;
constexpr uintptr_t kInitNewGame = 0x228490;
constexpr uintptr_t kGlobalParamsInit = 0x1F0960;
constexpr uintptr_t kPlotPurchaseCost = 0x121170;

constexpr uint32_t kOffBuyRange = 0x124;

const cr::CodeCheck kChecks[] = {
    {"CityHexspace::ComputePlotsFromRadius", kComputePlots, 0,
     "40 53 48 83 EC 20 8B D9 85 C9 75 09 8D 41 01 48 83 C4 20 5B C3"},
    {"CityHexspace::GetPlotFromCenterLocation", kGetPlotFromCenter, 0,
     "48 89 5C 24 20 56 48 83 EC 20 81 39 F1 D8 FF FF"},
    {"CityHexspace::GetPlotFromCenterLocation tables", kGetPlotFromCenter, 0x4E,
     "48 8D 05 ?? ?? ?? ?? 44 8B 8C B0 ?? ?? ?? ?? 44 8B 94 B0 ?? ?? ?? ??"},
    {"CityHexspace::GetPlotFromCenterLocation map call", kGetPlotFromCenter, 0x133, "FF 50 50"},
    {"CityHexspace::EditPlotFromCenterLocation", kEditPlotFromCenter, 0,
     "48 89 5C 24 20 56 48 83 EC 20 81 39 F1 D8 FF FF"},
    {"CityHexspace::EditPlotFromCenterLocation tables", kEditPlotFromCenter, 0x4E,
     "48 8D 05 ?? ?? ?? ?? 44 8B 8C B0 ?? ?? ?? ?? 44 8B 94 B0 ?? ?? ?? ??"},
    {"CityHexspace::EditPlotFromCenterLocation map call", kEditPlotFromCenter, 0x133, "FF 50 38"},
    {"CityHexspace::GetCityIndexFromPlot_2", kCityIndexFromPlot, 0,
     "48 89 5C 24 08 44 8B 1A 41 8B D8 44 8B 11 45 2B DA"},
    {"CityHexspace::GetCityIndexFromPlot_2 table", kCityIndexFromPlot, 0x101, "48 8D 0D ?? ?? ?? ??"},
    {"Context::Instance::SetConfiguration", kSetConfiguration, 0,
     "48 89 5C 24 08 57 48 83 EC 20 48 8D B9 80 0D 00 00 48 8B CF E8 ?? ?? ?? ??"},
    {"Game::Initializer::InitializeNewGame", kInitNewGame, 0,
     "48 89 5C 24 18 55 56 57 41 54 41 55 41 56 41 57"},
    {"Game::GlobalParameters::Initialize", kGlobalParamsInit, 0,
     "48 8B C4 48 89 58 08 48 89 70 10 57 48 81 EC 90 00 00 00"},

    {"GlobalParameters CITY_MAX_BUY_PLOT_RANGE field", kGlobalParamsInit, 0x967,
     "4C 8D 8F 24 01 00 00 C7 44 24 20 03 00 00 00 4C 8D 05 ?? ?? ?? ??"},
};

const cr::CodeCheck kBuyRangeAnchor = {
    "City::Gold::GetPlotPurchaseCost range test", kPlotPurchaseCost, 0x6D,
    "E8 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ?? 3B 81 24 01 00 00 0F 8F ?? ?? ?? ??"};

struct PatchSite {
    const char* what;
    uintptr_t entryRva;
    uint32_t offset;
    const char* pattern;
    uint32_t immOff;
    uint32_t immSize;
    uint8_t* addr;
    bool patched;
};
PatchSite g_sites[] = {

    {"Map::Improvement::Builder::CanHaveDistrict distance test", 0x25A53E, 0x4D,
     "E8 ?? ?? ?? ?? 83 F8 03 7F 71", 7, 1, nullptr, false},
    {"Map::Improvement::Builder::CanHaveWonder distance test", 0x25BB38, 0xAA,
     "E8 ?? ?? ?? ?? 83 F8 03 7E 07", 7, 1, nullptr, false},

    {"City::Culture::CanSwapPlotFromCity distance test", 0x11B676, 0x5E,
     "E8 ?? ?? ?? ?? 83 F8 03 0F 8F ?? ?? ?? ??", 7, 1, nullptr, false},

    {"AI::CityBuild::CalculateYields neighbour radius", 0x3E066A, 0x50,
     "E8 ?? ?? ?? ?? 48 8B D0 4C 8D 4D C7 41 B8 03 00 00 00 48 8B CF", 14, 4, nullptr, false},

    {"AI Homeland resource-grab distance test", 0x4BAA70, 0x69,
     "E8 ?? ?? ?? ?? 4C 8B 74 24 30 48 8B 7C 24 40 48 8B 74 24 78 48 8B 6C 24 70 83 F8 03 7E 2C",
     27, 1, nullptr, false},

    {"AI culture-bomb value distance test", 0x526E50, 0x40,
     "E8 ?? ?? ?? ?? 83 F8 03 0F 8F ?? ?? ?? ??", 7, 1, nullptr, false},

    {"Requirements::CityHasXFeatureType neighbour radius", 0x839490, 0x93,
     "41 B8 03 00 00 00 48 89 4C 24 20 4C 8D 4C 24 38", 2, 4, nullptr, false},
};

const char* const kOptionId = "CITYRANGE_RINGS";

typedef int (*CpfrFn)(int);
typedef void* (*PlotFn)(int*, unsigned);
typedef int (*IndexFn)(int*, int*, unsigned, unsigned, char, char);
typedef uintptr_t (*Fn2)(void*, void*);
typedef uintptr_t (*Fn3)(void*, void*, void*);

CpfrFn o_Cpfr = nullptr;
PlotFn o_GetPlot = nullptr;
PlotFn o_EditPlot = nullptr;
IndexFn o_CityIndex = nullptr;
Fn2 o_SetConfiguration = nullptr;
Fn3 o_InitNewGame = nullptr;
Fn2 o_GlobalParamsInit = nullptr;

volatile LONG g_active = 0;
volatile LONG g_rings = 3;
cr::ConfigSlot g_cfg;
void** g_globalParamsSlot = nullptr;
uint32_t g_optionKey = 0;
SRWLOCK g_applyLock = SRWLOCK_INIT;
int g_buyRaisedFrom = 0;
void* g_buyRaisedOn = nullptr;

inline bool Ring5() { return g_active && g_rings >= 5; }

int D_Cpfr(int r) {

    if (r == 2 && g_active) return rings::PlotCount(g_rings) - 18;
    return rings::PlotsWithin(r);
}

void* PlotFromCenter(PlotFn orig, int* center, unsigned idx) {
    if (Ring5() && idx >= (unsigned)rings::kNative && idx < (unsigned)rings::kMax) {
        if (center[0] < -9998 || center[1] < -9998) return nullptr;
        int xy[2];
        rings::OffsetFromCenter(center[0], center[1], (int)idx, &xy[0], &xy[1]);

        return orig(xy, 0);
    }
    return orig(center, idx);
}
void* D_GetPlot(int* center, unsigned idx) { return PlotFromCenter(o_GetPlot, center, idx); }
void* D_EditPlot(int* center, unsigned idx) { return PlotFromCenter(o_EditPlot, center, idx); }

int D_CityIndex(int* center, int* plot, unsigned w, unsigned h, char wx, char wy) {
    const int r = o_CityIndex(center, plot, w, h, wx, wy);
    if (r != -1 || !Ring5()) return r;
    return rings::CityIndex(center[0], center[1], plot[0], plot[1], w, h, wx != 0, wy != 0, 5);
}

void EnforceBuyRange(void* gp, const char* why) {
    if (!gp) return;
    int* field = reinterpret_cast<int*>(static_cast<uint8_t*>(gp) + kOffBuyRange);
    const int n = g_rings;
    if (n > 3 && *field < n) {
        if (g_buyRaisedOn != gp) g_buyRaisedFrom = *field;
        g_buyRaisedOn = gp;
        cr::Log("CITY_MAX_BUY_PLOT_RANGE %d -> %d (%s)", *field, n, why);
        *field = n;
    } else if (n == 3 && g_buyRaisedOn == gp) {
        cr::Log("CITY_MAX_BUY_PLOT_RANGE %d -> %d restored (%s)", *field, g_buyRaisedFrom, why);
        *field = g_buyRaisedFrom;
        g_buyRaisedOn = nullptr;
    }
}

void ApplyPatches(int n) {
    HookAPI* api = cr::Api();
    for (auto& s : g_sites) {
        if (s.patched) {
            if (api->Unpatch(s.addr)) s.patched = false;
            else cr::Log("could not restore %s", s.what);
        }
        if (n == 3 || s.patched) continue;
        uint8_t bytes[4] = {0, 0, 0, 0};
        memcpy(bytes, &n, s.immSize);
        if (api->Patch(s.addr, bytes, s.immSize)) s.patched = true;
        else cr::Log("could not patch %s; that rule stays at 3 rings", s.what);
    }
}

void Refresh(const char* why) {
    if (!g_active) return;
    int64_t v = 0;
    const cr::CfgRead r = cr::ReadConfigInt(g_cfg, g_optionKey, &v);
    int n = 3;
    if (r == cr::CfgRead::Ok) {
        n = (int)(v < 3 ? 3 : v > 5 ? 5 : v);
        if (n != v) cr::Log("%s = %lld is outside 3..5, using %d", kOptionId, (long long)v, n);
    } else if (r != cr::CfgRead::Missing) {
        cr::Log("%s could not be read (%s), using 3 rings", kOptionId, cr::CfgReadName(r));
    }
    AcquireSRWLockExclusive(&g_applyLock);
    const LONG old = InterlockedExchange(&g_rings, n);
    if (old != n || r != cr::CfgRead::Ok)
        cr::Log("city work range = %d rings (%s; option %s)", n, why, cr::CfgReadName(r));
    ApplyPatches(n);
    if (g_globalParamsSlot) EnforceBuyRange(*g_globalParamsSlot, why);
    ReleaseSRWLockExclusive(&g_applyLock);
}

uintptr_t D_SetConfiguration(void* ctx, void* cfg) {
    const uintptr_t r = o_SetConfiguration(ctx, cfg);
    Refresh("configuration set");
    return r;
}

uintptr_t D_InitNewGame(void* init, void* cfg, void* p3) {
    Refresh("new game");
    return o_InitNewGame(init, cfg, p3);
}

uintptr_t D_GlobalParamsInit(void* gp, void* db) {
    const uintptr_t r = o_GlobalParamsInit(gp, db);
    if (g_active) {
        AcquireSRWLockExclusive(&g_applyLock);
        if (g_buyRaisedOn == gp) g_buyRaisedOn = nullptr;
        EnforceBuyRange(gp, "global parameters loaded");
        ReleaseSRWLockExclusive(&g_applyLock);
    }
    return r;
}

bool CheckNativeTables(uint8_t* getPlot, uint8_t* cityIndex) {
    uint8_t* base = cr::ResolveEntry(kGetPlotFromCenter) - kGetPlotFromCenter;
    uint8_t* refs = getPlot + 0x4E;
    if (cr::RipTarget(refs, 3, 7) != base) {
        cr::Log("table base check failed");
        return false;
    }
    int32_t dxRva, dyRva;
    memcpy(&dxRva, refs + 7 + 4, 4);
    memcpy(&dyRva, refs + 15 + 4, 4);
    const int32_t* dx = reinterpret_cast<const int32_t*>(base + dxRva);
    const int32_t* dy = reinterpret_cast<const int32_t*>(base + dyRva);
    const int32_t* idx9 = reinterpret_cast<const int32_t*>(cr::RipTarget(cityIndex + 0x101, 3, 7));
    if (!cr::IsReadable(dx, 61 * 4) || !cr::IsReadable(dy, 61 * 4) || !cr::IsReadable(idx9, 81 * 4))
        return false;
    for (int i = 0; i < rings::kNative; ++i) {
        if (dx[i] != rings::DX(i) || dy[i] != rings::DY(i)) {
            cr::Log("ring table differs from the game at index %d", i);
            return false;
        }
    }
    for (int u = -4; u <= 4; ++u)
        for (int v = -4; v <= 4; ++v)
            if (idx9[(u + 4) * 9 + (v + 4)] != rings::IndexOf(u, v, 4)) {
                cr::Log("reverse ring table differs from the game at (%d,%d)", u, v);
                return false;
            }
    return true;
}

struct HookSpec {
    const char* what;
    uintptr_t rva;
    void* detour;
    void** original;
};

}

extern "C" __declspec(dllexport) int OnLoad(HookContext* ctx) {
    if (!HookContext_IsCompatible(ctx)) return 0;
    HookAPI* api = HookAPI_Resolve(ctx);
    if (!HookAPI_RequireAll(api, &HookAPI::Log, &HookAPI::InstallHook, &HookAPI::ResolveByRva,
                            &HookAPI::GetSymbolDbState, &HookAPI::GetSymbolDbMatchRatio,
                            &HookAPI::MakeHash, &HookAPI::IsImageLoaded, &HookAPI::Patch,
                            &HookAPI::Unpatch))
        return 0;
    cr::Api() = api;
    cr::Log("version %s loading", CRNG_VERSION);

    if (!api->IsImageLoaded(cr::kImage)) {
        cr::Log("GameCore_XP2_FinalRelease.dll is not loaded (not a Gathering Storm game); inactive");
        return 0;
    }
    if (!cr::CheckSymbolDb()) {
        cr::Log("unsupported game version: nothing installed, the game runs unmodified");
        return 0;
    }

    bool ok = true;
    for (const auto& c : kChecks) ok = (cr::Verify(c) != nullptr) && ok;
    for (auto& s : g_sites) {
        cr::CodeCheck c = {s.what, s.entryRva, s.offset, s.pattern};
        uint8_t* at = cr::Verify(c);
        s.addr = at ? at + s.immOff : nullptr;
        s.patched = false;
        ok = (at != nullptr) && ok;
    }
    uint8_t* buy = cr::Verify(kBuyRangeAnchor);
    if (buy) g_globalParamsSlot = reinterpret_cast<void**>(cr::RipTarget(buy + 5, 3, 7));
    ok = buy && ok;
    ok = cr::ResolveConfigSlot(&g_cfg) && ok;
    if (ok) ok = CheckNativeTables(cr::ResolveEntry(kGetPlotFromCenter),
                                   cr::ResolveEntry(kCityIndexFromPlot));
    if (!ok) {
        cr::Log("unsupported game version: nothing installed, the game runs unmodified");
        return 0;
    }
    g_optionKey = api->MakeHash(kOptionId);

    const HookSpec hooks[] = {
        {"CityHexspace::GetPlotFromCenterLocation", kGetPlotFromCenter, (void*)&D_GetPlot, (void**)&o_GetPlot},
        {"CityHexspace::EditPlotFromCenterLocation", kEditPlotFromCenter, (void*)&D_EditPlot, (void**)&o_EditPlot},
        {"CityHexspace::GetCityIndexFromPlot", kCityIndexFromPlot, (void*)&D_CityIndex, (void**)&o_CityIndex},
        {"Game::GlobalParameters::Initialize", kGlobalParamsInit, (void*)&D_GlobalParamsInit, (void**)&o_GlobalParamsInit},
        {"Game::Initializer::InitializeNewGame", kInitNewGame, (void*)&D_InitNewGame, (void**)&o_InitNewGame},
        {"Context::Instance::SetConfiguration", kSetConfiguration, (void*)&D_SetConfiguration, (void**)&o_SetConfiguration},
        {"CityHexspace::ComputePlotsFromRadius", kComputePlots, (void*)&D_Cpfr, (void**)&o_Cpfr},
    };
    for (const auto& h : hooks) {
        void* target = cr::ResolveEntry(h.rva);
        if (!api->InstallHook(target, h.detour, h.original) || !*h.original) {
            cr::LogHookConflict(h.what);
            return 1;
        }
    }
    InterlockedExchange(&g_active, 1);
    cr::Log("active; ring count comes from game option %s (3..5, absent = 3)", kOptionId);
    Refresh("plugin loaded");
    return 1;
}

extern "C" __declspec(dllexport) void OnUnload() {
    if (!g_active) return;
    AcquireSRWLockExclusive(&g_applyLock);
    InterlockedExchange(&g_rings, 3);
    ApplyPatches(3);
    InterlockedExchange(&g_active, 0);
    ReleaseSRWLockExclusive(&g_applyLock);
}

#ifdef CRNG_TESTING
extern "C" int CRNG_Test_IsActive() { return g_active ? 1 : 0; }
extern "C" int CRNG_Test_Rings() { return g_rings; }
extern "C" void CRNG_Test_Reset() {
    g_active = 0;
    g_rings = 3;
    g_globalParamsSlot = nullptr;
    g_buyRaisedOn = nullptr;
    g_buyRaisedFrom = 0;
    for (auto& s : g_sites) { s.addr = nullptr; s.patched = false; }
    o_Cpfr = nullptr; o_GetPlot = nullptr; o_EditPlot = nullptr; o_CityIndex = nullptr;
    o_SetConfiguration = nullptr; o_InitNewGame = nullptr; o_GlobalParamsInit = nullptr;
}
#endif
