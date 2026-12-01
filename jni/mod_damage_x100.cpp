#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <pthread.h>
#include <unistd.h>

// Alamat RVA HandleCombatInjure di libil2cpp.so
static constexpr uintptr_t RVA_HANDLE_COMBAT_INJURE = 0x2294E64;
static constexpr int DAMAGE_MULTIPLIER = 100;

// Referensi enum ACTOR_TYPE (untuk pengembangan filter pihak/target bila diperlukan):
// AT_MainPlayer = 1, AT_Monster = 2, AT_PVENetMonster = 11
enum ActorTypeEnum : int {
    AT_NONE            = 0,
    AT_MAIN_PLAYER     = 1,
    AT_MONSTER         = 2,
    AT_PVE_NET_MONSTER = 11
};

static uintptr_t get_module_base(const char* module_name) {
    FILE* fp = std::fopen("/proc/self/maps", "r");
    if (!fp) {
        return 0;
    }

    uintptr_t base_addr = 0;
    char line[512];

    while (std::fgets(line, sizeof(line), fp)) {
        if (std::strstr(line, module_name) != nullptr) {
            char* dash = std::strchr(line, '-');
            if (dash != nullptr) {
                *dash = '\0';
                base_addr = static_cast<uintptr_t>(std::strtoull(line, nullptr, 16));
                if (base_addr != 0) {
                    break;
                }
            }
        }
    }

    std::fclose(fp);
    return base_addr;
}

using HandleCombatInjureFn = bool (*)(
    void* instance,
    void* command,
    int hurtVal,
    int physicalVal,
    int magicalVal,
    int boundVal,
    bool critical,
    int showType,
    int projectionVal
);

static HandleCombatInjureFn orig_HandleCombatInjure = nullptr;

bool hook_HandleCombatInjure(
    void* instance,
    void* command,
    int hurtVal,
    int physicalVal,
    int magicalVal,
    int boundVal,
    bool critical,
    int showType,
    int projectionVal
) {
    if (hurtVal > 0)     hurtVal     *= DAMAGE_MULTIPLIER;
    if (physicalVal > 0) physicalVal *= DAMAGE_MULTIPLIER;
    if (magicalVal > 0)  magicalVal  *= DAMAGE_MULTIPLIER;

    return orig_HandleCombatInjure(
        instance,
        command,
        hurtVal,
        physicalVal,
        magicalVal,
        boundVal,
        critical,
        showType,
        projectionVal
    );
}

static void* mod_thread(void*) {
    uintptr_t il2cpp_base = 0;

    while (il2cpp_base == 0) {
        il2cpp_base = get_module_base("libil2cpp.so");
        usleep(250000);
    }

    uintptr_t target_addr = il2cpp_base + RVA_HANDLE_COMBAT_INJURE;

    // Sambungkan ke library hook native (misalnya DobbyHook) saat build .so:
    // DobbyHook(
    //     reinterpret_cast<void*>(target_addr),
    //     reinterpret_cast<void*>(hook_HandleCombatInjure),
    //     reinterpret_cast<void**>(&orig_HandleCombatInjure)
    // );
    (void)target_addr;

    return nullptr;
}

__attribute__((constructor))
void on_mod_load() {
    pthread_t t;
    pthread_create(&t, nullptr, mod_thread, nullptr);
    pthread_detach(t);
}
