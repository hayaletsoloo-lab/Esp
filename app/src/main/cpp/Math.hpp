#pragma once
#include <array>
#include <cmath>
#include <optional>

struct Vec3 { float x{}, y{}, z{}; };
struct Vec2 { float x{}, y{}; };

// Satır-major düzen, clip = M * (x,y,z,1)^T. Bellekte column-major ise Transpose et.
using Mat4 = std::array<float, 16>;

inline Mat4 Transpose(const Mat4& m) {
    Mat4 t{};
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c) t[c * 4 + r] = m[r * 4 + c];
    return t;
}

inline bool IsFinite(const Vec3& v) {
    return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
}

// Kamera arkasında veya geçersizse nullopt. Ekran: sol-üst orijin, piksel.
inline std::optional<Vec2> WorldToScreen(const Mat4& m, const Vec3& p, float width, float height) {
    if (width <= 0.f || height <= 0.f || !IsFinite(p)) return std::nullopt;
    const float cx = m[0] * p.x + m[1] * p.y + m[2]  * p.z + m[3];
    const float cy = m[4] * p.x + m[5] * p.y + m[6]  * p.z + m[7];
    const float cw = m[12] * p.x + m[13] * p.y + m[14] * p.z + m[15];
    if (!std::isfinite(cw) || cw < 0.001f) return std::nullopt;
    const float nx = cx / cw, ny = cy / cw;
    return Vec2{ (nx * 0.5f + 0.5f) * width, (1.0f - (ny * 0.5f + 0.5f)) * height };
}
