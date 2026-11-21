#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <limits>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using Bytes = std::vector<uint8_t>;
using Offset = uint32_t;

// The engine owns the original buffer (+0x10) and size (+0x18).
struct Resource {
    void* vtable;
    uint8_t unused[0x28 - sizeof(void*)];
    uint32_t serviced;
    uint32_t size;
    uint8_t* data;
};
static_assert(sizeof(Resource) == 0x34);

static std::mutex buffersMutex;
static std::unordered_map<Resource*, Bytes> buffers;
constexpr size_t FileHeader = 12;
// Leave room before the model data for the engine's resource pointer.
constexpr size_t Prefix = 16;

static Offset get(const uint8_t* p) {
    Offset v;
    std::memcpy(&v, p, sizeof(v));
    return v;
}
static void put(uint8_t* p, Offset v) { std::memcpy(p, &v, sizeof(v)); }

// PC mesh types share a header and have different data after it.
struct MeshLayout {
    Offset flags, extraBytes;
    Offset k1First, k1Second, k2First, k2Second;
};
static const MeshLayout* meshLayout(Offset flags) {
    static constexpr MeshLayout layouts[] = {
        {0x21, 0, 4216656, 4216672, 4216880, 4216896},    // trimesh
        {0x61, 100, 4216592, 4216608, 4216816, 4216832},  // skin
        {0x221, 4, 4216656, 4216672, 4216880, 4216896},    // AABB mesh (tree root offset)
        {0x821, 20, 4216656, 4216672, 4216880, 4216896},  // lightsaber blade
        {0x121, 28, 4216640, 4216624, 4216864, 4216848},  // danglymesh
    };
    for (const auto& layout : layouts)
        if (layout.flags == flags) return &layout;
    return nullptr;
}

static bool adaptMeshes(const Resource& res, Bytes& result) {
    if (!res.data || res.size < FileHeader + 196 || get(res.data) != 0 ||
        get(res.data + 4) != res.size - FileHeader)
        return false;
    const uint8_t* mdl = res.data + FileHeader;
    const Offset length = res.size - FileHeader;
    if (get(mdl) != 4273776 || get(mdl + 4) != 4216096)
        return false;

    // Check dummy animation trees before moving the base mesh headers.
    const Offset animationCount = get(mdl + 92);
    const Offset table = get(mdl + 88);
    if (animationCount && (table > length || animationCount > (length - table) / 4))
        return false;
    std::unordered_set<Offset> seen;
    for (Offset i = 0; i < animationCount; ++i) {
        const Offset animation = get(mdl + table + 4 * i);
        if (!animation || animation > length - 136 || get(mdl + animation) != 4273392 ||
            get(mdl + animation + 4) != 4451552)
            return false;
        std::vector<Offset> pending{get(mdl + animation + 40)};
        for (size_t i = 0; i < pending.size(); ++i) {
            const Offset node = pending[i];
            if (node > length - 80 || !seen.emplace(node).second ||
                (get(mdl + node) & 0xffff) != 1 || get(mdl + node + 8) != animation)
                return false;
            const Offset children = get(mdl + node + 44), n = get(mdl + node + 48);
            if (n && (children > length || n > (length - children) / 4 ||
                      pending.size() + uint64_t(n) > length / 80))
                return false;
            for (Offset j = 0; j < n; ++j)
                pending.push_back(get(mdl + children + 4 * j));
        }
    }

    // Inherited nodes count toward the total, but only local nodes occupy this buffer.
    const Offset count = (std::min)(get(mdl + 44), length / 80);
    if (!count)
        return false;
    std::vector<Offset> nodes{get(mdl + 40)};
    std::unordered_map<Offset, Offset> relocated;
    size_t end = length;
    for (size_t i = 0; i < nodes.size(); ++i) {
        const Offset node = nodes[i];
        if (node > length - 80 || !relocated.emplace(node, node).second)
            return false;
        const uint32_t flags = get(mdl + node) & 0xffff;
        if (const auto* layout = meshLayout(flags)) {
            const Offset extra = layout->extraBytes;
            if (length - node < 80 + 332 + extra ||
                get(mdl + node + 80) != layout->k1First ||
                get(mdl + node + 84) != layout->k1Second ||
                end > UINT32_MAX - Prefix - FileHeader - 423 - extra)
                return false;
            end = (end + 3) & ~size_t(3);
            relocated[node] = static_cast<Offset>(end);
            end += 80 + 340 + extra;
        } else if (flags == 3 || flags == 5) {
            if (length - node < 80u + (flags == 3 ? 92u : 224u)) return false;
        } else if (flags == 0x11) {
            // Reference nodes keep their 32-byte model name and reattachable flag.
            if (length - node < 80 + 36) return false;
        } else if (flags != 1) {
            return false;
        }
        const Offset children = get(mdl + node + 44), n = get(mdl + node + 48);
        if (nodes.size() > count || n > count - nodes.size() ||
            (n && (children > length || n > (length - children) / 4)))
            return false;
        for (Offset j = 0; j < n; ++j)
            nodes.push_back(get(mdl + children + j * 4));
    }
    // Character bodies can declare more nodes than their local geometry tree.
    if (end == length)
        return false;

    result.resize(Prefix + FileHeader + end);
    auto* file = result.data() + Prefix;
    std::memcpy(file, res.data, res.size);
    auto* out = file + FileHeader;
    put(file + 4, static_cast<Offset>(end));
    put(out, 4285200);
    put(out + 4, 4216320);
    for (Offset i = 0; i < animationCount; ++i) {
        const Offset animation = get(mdl + table + 4 * i);
        put(out + animation, 4284816);
        put(out + animation + 4, 4522928);
    }
    for (Offset node : nodes) {
        const Offset dst = relocated.at(node);
        if (dst != node) {
            auto* mesh = out + dst + 80;
            std::memcpy(out + dst, mdl + node, 80 + 314);
            const auto* layout = meshLayout(get(mdl + node) & 0xffff);
            put(mesh, layout->k2First);
            put(mesh + 4, layout->k2Second);
            // K2 adds dirt/hologram fields before the area, MDX and vertex offsets.
            std::memcpy(mesh + 324, mdl + node + 80 + 316, 16 + layout->extraBytes);
        }
        const Offset parent = get(mdl + node + 12);
        if (parent) put(out + dst + 12, relocated.at(parent));
        const Offset children = get(mdl + node + 44);
        for (Offset j = 0; j < get(mdl + node + 48); ++j) {
            const Offset slot = children + 4 * j;
            put(out + slot, relocated.at(get(mdl + slot)));
        }
    }
    put(out + 40, relocated.at(get(mdl + 40)));
    if (get(mdl + 168)) put(out + 168, relocated.at(get(mdl + 168)));
    return true;
}

extern "C" void __cdecl AdaptModel(Resource* res) noexcept {
    // Other CRes subclasses share this serviced callback.
    const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    if (reinterpret_cast<uintptr_t>(res->vtable) != base + 0x59ed5c)
        return;
    try {
        Bytes model;
        if (!adaptMeshes(*res, model))
            return;
        std::lock_guard<std::mutex> guard(buffersMutex);
        auto& buffer = buffers.insert_or_assign(res, std::move(model)).first->second;
        res->data = buffer.data() + Prefix;
        res->size = static_cast<uint32_t>(buffer.size() - Prefix);
    } catch (const std::exception&) {
        OutputDebugStringA("[K1ModelCompatibility] Could not adapt model.\n");
    }
}

extern "C" void __cdecl ReleaseModel(Resource* res) {
    std::lock_guard<std::mutex> guard(buffersMutex);
    buffers.erase(res);
}
