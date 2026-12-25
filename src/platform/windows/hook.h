#pragma once

#include <expected>

namespace s8::platform::windows {

struct Hook {
    void* target;
    void* original;
};

int initialize_hooks();
std::expected<Hook, int> create_hook(void* target, void* detour);
int enable_hook(const Hook& hook);
int disable_hook(const Hook& hook);

// Queued changes take effect together in apply_queued_hooks(), which suspends the
// process's threads once instead of once per hook.
int queue_enable_hook(const Hook& hook);
int queue_disable_hook(const Hook& hook);
int apply_queued_hooks();

// The caller must establish that no callback or trampoline remains in use.
int remove_hook(const Hook& hook);
int uninitialize_hooks();

} // namespace s8::platform::windows
