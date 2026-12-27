#pragma once
#include "genesis/m68k_ctx.h"
#include "genesis/genesis_bus.h"
#include <cstdint>

class GenesisRuntime;

namespace m68k {
    bool step_one(M68kContext& ctx, GenesisBus& bus, GenesisRuntime* rt = nullptr);
    void run_until_return(M68kContext& ctx, GenesisBus& bus, uint32_t stop_sp, GenesisRuntime* rt = nullptr, uint32_t max_steps = 500000u);
    void call_indirect(uint32_t target, M68kContext& ctx, GenesisBus& bus, GenesisRuntime* rt);
}
