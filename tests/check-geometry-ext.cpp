#include <cassert>
#include "templates/06-geometry/point.cpp"
#include "templates/06-geometry/convex-hull.cpp"
#include "templates/06-geometry/minkowski.cpp"
#include "templates/06-geometry/geometry-3d.cpp"
#include "templates/06-geometry/triangulation.cpp"

ld poly_area(const vector<Point>& p) {
    ld s = 0;
    for (int i = 0; i < (int)p.size(); ++i) s += cross(p[i], p[(i + 1) % p.size()]);
    return fabsl(s) * 0.5L;
}

int main() {
    mt19937 rng(6002);

    // 1. Minkowski sum vs convex_hull of all pairwise sums (80 random convex polygon pairs)
    for (int tc = 0; tc < 80; ++tc) {
        auto rand_hull = [&]() {
            vector<Point> pts(3 + rng() % 12);
            for (auto& p : pts) p = {(ld)(int(rng() % 21) - 10), (ld)(int(rng() % 21) - 10)};
            return convex_hull(pts);
        };
        auto A = rand_hull(), B = rand_hull();
        if (A.size() < 3 || B.size() < 3) continue;
        auto ms = minkowski_sum(A, B);
        vector<Point> all;
        for (auto& a : A)
            for (auto& b : B) all.push_back(a + b);
        auto brute = convex_hull(all);
        assert(fabsl(poly_area(ms) - poly_area(brute)) < 1e-7L);
    }

    // 2. 3D Convex Hull: cube + interior/face points + octahedron + 30 random 3D point clouds
    {
        vector<P3> cube;
        for (int x : {0, 1})
            for (int y : {0, 1})
                for (int z : {0, 1}) cube.push_back({(ld)x, (ld)y, (ld)z});
        cube.push_back({0.5L, 0.5L, 0.5L});
        cube.push_back({0.5L, 0.5L, 0.0L}); // face center
        auto faces = convex_hull_3d(cube);
        auto [area, vol] = hull3d_area_vol(cube, faces);
        assert(fabsl(area - 6.0L) < 1e-6L && fabsl(vol - 1.0L) < 1e-6L);
        assert(fabsl(dist_point_plane({0, 0, 5}, {0, 0, 0}, {1, 0, 0}, {0, 1, 0}) - 5.0L) < 1e-9L);

        // Regular octahedron vertices (+-1,0,0), (0,+-1,0), (0,0,+-1): vol = 4/3, area = 4*sqrt(3)
        vector<P3> oct = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
        auto ofaces = convex_hull_3d(oct);
        auto [oa, ov] = hull3d_area_vol(oct, ofaces);
        assert(fabsl(ov - 4.0L / 3.0L) < 1e-6L && fabsl(oa - 4.0L * sqrtl(3.0L)) < 1e-6L);

        // 30 random 3D point clouds: verify every point lies on/inside every hull face
        for (int tc = 0; tc < 30; ++tc) {
            int n = 6 + rng() % 18;
            vector<P3> pts(n);
            for (auto& pt : pts)
                pt = {(ld)(int(rng() % 21) - 10), (ld)(int(rng() % 21) - 10),
                      (ld)(int(rng() % 21) - 10)};
            auto fs = convex_hull_3d(pts);
            for (auto [a, b, c] : fs) {
                P3 nrm = cross3(pts[b] - pts[a], pts[c] - pts[a]);
                for (auto& pt : pts) assert(dot3(nrm, pt - pts[a]) <= 1e-5L);
            }
        }
    }

    // 3. Ear clipping triangulation: L-shape + 50 random non-convex star polygons
    {
        vector<Point> L = {{0, 0}, {2, 0}, {2, 1}, {1, 1}, {1, 2}, {0, 2}};
        auto tL = ear_clip_triangulate(L);
        assert(tL.size() == 4);
        ld aL = 0;
        for (auto [a, b, c] : tL) aL += fabsl(cross(L[b] - L[a], L[c] - L[a])) * 0.5L;
        assert(fabsl(aL - 3.0L) < 1e-9L);

        for (int tc = 0; tc < 50; ++tc) {
            int n = 4 + rng() % 15;
            vector<Point> poly(n);
            for (int i = 0; i < n; ++i) {
                ld ang = 2.0L * PI * i / n;
                ld rad = 1.0L + (ld)(rng() % 100) / 25.0L;
                poly[i] = {rad * cosl(ang), rad * sinl(ang)};
            }
            auto tris = ear_clip_triangulate(poly);
            assert((int)tris.size() == n - 2);
            ld sum_a = 0;
            for (auto [a, b, c] : tris) {
                ld cr = cross(poly[b] - poly[a], poly[c] - poly[a]);
                assert(sgn(cr) > 0);
                sum_a += cr * 0.5L;
            }
            assert(fabsl(sum_a - poly_area(poly)) < 1e-7L);
        }
    }
}
