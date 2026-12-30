// module/hello_module.cpp
//
// Purpose: the smallest useful civ4-mod-loader module. It changes nothing in the game. It reads one option,
//          writes a line to the loader's log, and says goodbye when the game closes.
// Authors: Matt Modene (@mattmodene)
//
// Built without a C runtime: no printf, no strlen, no new, no exceptions, no global constructors.

#include "sdk/civml_sdk.h"

namespace {

constexpr uint32_t kGreetingMax = 64;  // the same number as max_len in hello-module.module.ini
constexpr char     kDefaultGreeting[] = "Hello from my first module";

const CivmlHostApi* g_api = nullptr;

// What the loader learns about the module before it starts it.
const CivmlModuleDescriptor kDescriptor = {
    sizeof(CivmlModuleDescriptor),
    (CIVML_ABI_MAJOR << 16) | 0u,  // ABI 1.0: the oldest version that has everything this module calls
    "hello-module",                // must equal the DLL's file name without .dll
    "0.1.0",                       // must equal version= in the sidecar
    CIVML_TARGET_EXE,
    CIVML_EFFECT_PRESENTATION,     // it cannot change the outcome of a game
    CIVML_STATE_NONE,              // it keeps nothing that belongs in a save
    0u,                            // needs: depends on no phase, no game DLL, no Python, no symbol map
    nullptr,                       // mod_scope: not tied to any mod
};

bool is_printable(const char* text, uint32_t length) {
    for (uint32_t i = 0; i < length; ++i) {
        if (text[i] < 0x20 || text[i] > 0x7e) {
            return false;
        }
    }
    return true;
}

// Writes the configured greeting, or the default one. A bad value is never a reason to fail.
void log_greeting(CivmlModule* self) {
    char              text[kGreetingMax + 1];
    uint32_t          length = 0;
    const CivmlStatus status = g_api->option_get(self, "greeting", text, sizeof(text), &length);

    if (status == CIVML_OK && length > 0 && is_printable(text, length)) {
        g_api->log(self, CIVML_LOG_INFO, text);
        return;
    }
    const bool unset = status == CIVML_ERR_NOT_FOUND || (status == CIVML_OK && length == 0);
    if (!unset) {
        g_api->log(self, CIVML_LOG_WARN, "greeting: unusable value, using the default");
    }
    g_api->log(self, CIVML_LOG_INFO, kDefaultGreeting);
}

}  // namespace

CIVML_MODULE_EXPORT const CivmlModuleDescriptor* module_describe(void) {
    return &kDescriptor;
}

CIVML_MODULE_EXPORT CivmlStatus module_init(CivmlModule* self, const CivmlHostApi* api) {
    if (api == nullptr) {
        return CIVML_ERR_ARGUMENT;
    }
    g_api = api;
    log_greeting(self);
    return CIVML_OK;
}

CIVML_MODULE_EXPORT CivmlStatus module_on_phase(CivmlModule* self, const CivmlPhaseInfo* info) {
    if (info != nullptr && info->phase == CIVML_PHASE_SHUTDOWN) {
        g_api->log(self, CIVML_LOG_INFO, "goodbye: the game is closing");
    }
    return CIVML_OK;
}

// Called only when the loader disables the module, which includes a module_init that returned an error,
// so g_api may still be null. There is nothing to undo here.
CIVML_MODULE_EXPORT void module_shutdown(CivmlModule* self) {
    if (g_api != nullptr) {
        g_api->log(self, CIVML_LOG_INFO, "disabled: nothing to clean up");
    }
}
