#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
#include "Config.hpp"
#include "Math.hpp"

struct IMemoryReader {
    virtual ~IMemoryReader() = default;
    // Kısmi okuma = false. Sıfırla doldurup true dönmek yasak.
    virtual bool Read(std::uint64_t addr, void* out, std::size_t size) = 0;
};

struct PlayerSnapshot { Vec3 position; std::int32_t health; std::int32_t team; };
struct FrameSnapshot  { Mat4 matrix; std::vector<PlayerSnapshot> players; };

enum class FrameError { None, ConfigIncomplete, ReadFailed, Implausible };

// Okuma sırası ve işaretçi zinciri senin dump'ından gelecek; burada sadece iskelet ve doğrulama var.
FrameError BuildFrame(IMemoryReader& mem, const EspConfig& cfg, FrameSnapshot& out);
