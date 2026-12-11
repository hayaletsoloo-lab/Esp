#pragma once
#include <cstdint>
#include <optional>
#include <string_view>

// Her değer: hangi build'den geldiği + türü (RVA / runtime VA). Ayarsız = std::nullopt, 0 değil.
enum class AddrKind { Rva, RuntimeVa };

struct OffsetEntry {
    std::optional<std::uint64_t> value;   // nullopt = bilinmiyor
    AddrKind kind = AddrKind::Rva;
    std::string_view build = "UNKNOWN";   // dump'ı aldığın build
};

struct EspConfig {
    // Hepsi senden gelecek. Şu an bilinmiyor.
    OffsetEntry cameraMatrixPtr;     // viewProjection veya worldToCamera + projection kaynağı
    OffsetEntry playerListPtr;
    OffsetEntry playerPosField;
    OffsetEntry playerHealthField;
    OffsetEntry playerTeamField;

    std::uint32_t maxPlayers = 64;       // sınır, oyundan bağımsız güvenlik tavanı
    float maxAbsCoord = 100000.0f;       // makul olmayan koordinat eşiği
    bool matrixIsColumnMajor = true;     // VARSAYIM: doğrulanmadı
};

inline bool IsReady(const EspConfig& c) {
    return c.cameraMatrixPtr.value && c.playerListPtr.value && c.playerPosField.value;
}
