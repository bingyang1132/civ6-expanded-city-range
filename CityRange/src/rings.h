#pragma once

namespace rings {

constexpr int kMaxRing = 5;
constexpr int kNative = 61;
constexpr int kMax = 91;

constexpr int PlotsWithin(int r) { return r < 0 ? 0 : 1 + 3 * r * (r + 1); }
constexpr int PlotCount(int rings) { return PlotsWithin(rings); }

struct Tables {
    int dx[kMax];
    int dy[kMax];
    int index[2 * kMaxRing + 1][2 * kMaxRing + 1];
};

constexpr Tables Build() {
    Tables t{};
    for (int u = 0; u < 2 * kMaxRing + 1; ++u)
        for (int v = 0; v < 2 * kMaxRing + 1; ++v) t.index[u][v] = -1;
    int n = 0;
    t.dx[n] = 0; t.dy[n] = 0; t.index[kMaxRing][kMaxRing] = 0; ++n;
    const int dirs[6][2] = {{1, -1}, {0, -1}, {-1, 0}, {-1, 1}, {0, 1}, {1, 0}};
    for (int r = 1; r <= kMaxRing; ++r) {
        int x = 0, y = r;
        t.dx[n] = x; t.dy[n] = y; t.index[x + kMaxRing][y + kMaxRing] = n; ++n;
        for (int d = 0; d < 6; ++d) {
            const int steps = (d == 5) ? r - 1 : r;
            for (int s = 0; s < steps; ++s) {
                x += dirs[d][0];
                y += dirs[d][1];
                t.dx[n] = x; t.dy[n] = y; t.index[x + kMaxRing][y + kMaxRing] = n; ++n;
            }
        }
    }
    return t;
}

inline constexpr Tables kTables = Build();

constexpr int DX(int i) { return kTables.dx[i]; }
constexpr int DY(int i) { return kTables.dy[i]; }

constexpr int Abs(int v) { return v < 0 ? -v : v; }
constexpr int HexDist(int u, int v) {
    return ((u ^ v) < 0) ? (Abs(u) > Abs(v) ? Abs(u) : Abs(v)) : Abs(u) + Abs(v);
}

constexpr int IndexOf(int u, int v, int maxRing) {
    if (HexDist(u, v) > maxRing || maxRing > kMaxRing) return -1;
    return kTables.index[u + kMaxRing][v + kMaxRing];
}

constexpr int FloorHalf(int v) { return v < 0 ? (v - 1) / 2 : v >> 1; }

inline void OffsetFromCenter(int cx, int cy, int idx, int* x, int* y) {
    *y = cy + DY(idx);
    *x = cx - FloorHalf(cy) + DX(idx) + FloorHalf(*y);
}

inline int WrapDelta(int d, unsigned size, bool wrap) {
    if (!wrap) return d;
    const int half = (int)(size >> 1);
    if (half < d) return d - (int)size;
    if (d < -half) return d + (int)size;
    return d;
}

inline int CityIndex(int cx, int cy, int px, int py, unsigned w, unsigned h, bool wx, bool wy,
                     int maxRing) {
    const int dx = WrapDelta(px - cx, w, wx);
    const int dy = WrapDelta(py - cy, h, wy);
    const int u = WrapDelta(FloorHalf(cy) - FloorHalf(cy + dy) + dx, w, wx);
    return IndexOf(u, dy, maxRing);
}

}
