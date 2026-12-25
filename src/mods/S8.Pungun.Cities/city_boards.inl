// Included in city_map.cpp to share the atlas, city and layout helpers.
namespace small_maps {
boards::Locations points{};
std::array<boards::Placement,boards::capacity> placements{};
std::map<std::uintptr_t,boards::Stage> stages;
std::mutex stage_mutex;
int size{};
bool draw_roads{};

void mini_layout(Registers& r) {
    // 1D13E60 copies the rows synchronously. Do not extend the caller's stack.
    static thread_local boards::Layout layout{};
    if(r.r8!=boards::first || !r.rdx)return;

    const int count=boards::extend(layout,reinterpret_cast<const boards::Row*>(r.rdx),points,size,draw_roads);
    if(!count)return;

    r.rdx=reinterpret_cast<std::uintptr_t>(layout.data());
    r.r8=count;
}

void mini_ready(Registers& r) {
    const auto dialog=r.r15;
    const auto count=get<int>(dialog+0x150);
    const auto array=get<std::uintptr_t>(dialog+0x148);
    if(!array || count<size)return;

    if(draw_roads && count==size+1) {
        const auto pane=slot_at(array,size);
        if(pane) {
            const auto owner=get<std::uintptr_t>(dialog+0x98);
            if(!owner || !get<std::uintptr_t>(owner+0x10) ||
               !paint(dialog,pane,"mini-roads","mini-roads")) {
                set_visible(pane,0);
                report("소지도 도로 레이어 등록 실패");
            }
        }
    }

    // The original call immediately after this hook refreshes mode 0 for
    // all signboards. Its other modes (district, region, etc.) stay native.
    static std::atomic<bool> first{true};
    if(first.exchange(false)) report("소지도 등록 "+std::to_string(count)+"칸, 도시 "+std::to_string(size-1)+"곳");
}

// 1897820 builds both board variants. Keep the native per-city validity,
// district -> force lookup, neutral model and force palette selection.
// Its input iterator is a pair of pointers to {city,next} nodes.
void begin_stage(Registers& r) {
    const auto sp=reinterpret_cast<std::uintptr_t>(&r)+sizeof(Registers);
    const auto root=get<std::uintptr_t>(fn(ROOT_POINTER_RVA));
    if(!root || !get<std::uintptr_t>(root+CITY_TABLE_OFFSET+8))return;

    std::lock_guard guard(stage_mutex);
    auto& stage=stages[r.r14];
    const auto head=stage.refresh(size,[](int id){return city_object(id);});
    put(sp+0x48,head);
    put<std::uintptr_t>(sp+0x50,0);
}

void piece_slot(Registers& r) {
    const auto id=static_cast<int>(r.rsi);
    if(id>0 && id<boards::first)return;

    std::lock_guard guard(stage_mutex);
    const auto it=stages.find(r.r14);
    if(it==stages.end() || id<boards::first || id>=size) {
        reinterpret_cast<BranchFrame&>(r).continuation=fn(0x1897ADF);
        return;
    }

    auto& stage=it->second;
    const auto& source=placements[id].ids;

    for(int anchor:source) {
        if(!stage.ready[anchor]) {
            reinterpret_cast<BranchFrame&>(r).continuation=fn(0x1897ADF);
            return;
        }
    }

    // RCX has the city plus the native bank offset (0 or 51). Borrow a
    // known transform only. RDI already holds the real owner's piece.
    r.rcx=r.rcx-r.rsi+source[0];
    // All four subsequent uses of RSI index [r14 + 0xf8 + rsi*8].
    // Redirect just that effective address, leaving +0x298 untouched.
    r.rsi=(stage.slot(id)-(r.r14+0xf8))/sizeof(std::uintptr_t);
}

void place_piece(Registers& r) {
    const auto city=get<std::uintptr_t>(r.rbx);
    const auto id=get<std::uint8_t>(city+8);
    if(!id || id>=size)return;

    const auto xyz=reinterpret_cast<std::uintptr_t>(&r)+sizeof(Registers)+0x60;
    std::lock_guard guard(stage_mutex);
    const auto it=stages.find(r.r14);
    if(it==stages.end())return;

    auto& stage=it->second;
    if(id<boards::first) {
        const auto v=get<boards::Vec3>(xyz);
        stage.ready[id]=std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]);
        stage.anchors[id]=v;
    } else {
        put(xyz,placements[id].position(stage.anchors));
    }
}

void release_pieces(Registers& r) {
    if(r.rbp!=1)return;

    std::lock_guard guard(stage_mutex);
    const auto it=stages.find(r.r14);
    if(it==stages.end())return;

    auto& stage=it->second;
    if(r.rdi==r.r14+0x290) {
        // Replay advances the pointer and decrements the counter. Reuse
        // the exact native detach and release sequence for the next 16.
        r.rdi=stage.slot(boards::first)-8;
        r.rbp=1+size-boards::first;
    } else if(r.rdi==stage.slot(size-1)) {
        stages.erase(it);
    }
}

bool prepare(std::span<const Signboard> extra,std::vector<MidHook>& hooks) {
    if(extra.empty() || extra.size()>boards::capacity-boards::first)return false;

    size=boards::first+static_cast<int>(extra.size());
    std::memcpy(points.data(),reinterpret_cast<const void*>(fn(0x2C113B0)),boards::first*sizeof(Signboard));
    std::copy(extra.begin(),extra.end(),points.begin()+boards::first);

    for(int i=boards::first;i<size;++i) {
        placements[i]=boards::placement(points,i);
        if(!placements[i].ids[0])return false;
    }

    draw_roads=size==boards::capacity && std::filesystem::exists(state->folder/"mini-roads.g1t");
    if(draw_roads)state->place["mini-roads"]={0,0,712,472};
    const auto module=state->module;
    std::array<MidHook,6> h{};
    if(!prepare_mid_hook(module,0x134D2A6,{0xe8,0xb5,0x6b,0x9c,0x00},mini_layout,h[0])
        || !prepare_mid_hook(module,0x134D4FD,{0xe8,0xbe,0x01,0x00,0x00},mini_ready,h[1])
        || !prepare_mid_hook(module,0x1896E76,{0x48,0x83,0xc7,8,0x48,0x83,0xed,1},release_pieces,h[2])
        || !prepare_mid_hook(module,0x1897A9E,{0x48,0x8b,7,0x48,0x8d,0x54,0x24,0x60},place_piece,h[3])
        || !prepare_mid_hook(module,0x18979D4,{0x44,0x8b,0x84,0x88,0x8c,0x39,0x50,3},piece_slot,h[4],
            Replay::original,true)
        || !prepare_mid_hook(module,0x18978D9,{0x48,0x8b,0x5c,0x24,0x48},begin_stage,h[5]))return false;

    hooks.insert(hooks.end(),h.begin(),h.end());
    return true;
}
} // namespace small_maps
