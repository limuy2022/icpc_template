#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/06-geometry/point.cpp"
#include "templates/06-geometry/segment.cpp"
#include "templates/06-geometry/polygon.cpp"
#include "templates/06-geometry/convex-hull.cpp"
#include "templates/06-geometry/convex-query.cpp"
#include "templates/06-geometry/min-bounding-box.cpp"
#include "templates/06-geometry/dynamic-hull.cpp"
#include "templates/06-geometry/minimum-enclosing-circle.cpp"
#include "templates/06-geometry/circle-area-tangents.cpp"
#include "templates/06-geometry/circle-union.cpp"
#include "templates/06-geometry/segments-any-intersect.cpp"
#include "templates/06-geometry/planar-dual.cpp"
#include "templates/06-geometry/incircle.cpp"
#include "templates/06-geometry/delaunay.cpp"
#include "templates/06-geometry/geometry-3d.cpp"
#include "templates/06-geometry/geometry-3d-ops.cpp"
#include "templates/06-geometry/int-point.cpp"

int main() {
    mt19937 rng(6003);
    auto ri = [&](int l, int r) { return l + int(rng() % (r - l + 1)); };

    // 1. polar_cmp, reflect, point_line_distance, polygon_area, polygon_centroid
    {
        vector<Point> pts;
        for (int x = -3; x <= 3; ++x)
            for (int y = -3; y <= 3; ++y)
                if (x || y) pts.push_back({(ld)x, (ld)y});
        sort(pts.begin(), pts.end(), polar_cmp);
        for (int i = 0; i + 1 < (int)pts.size(); ++i) {
            assert(!polar_cmp(pts[i + 1], pts[i]));
            ld a1 = atan2l(pts[i].y, pts[i].x), a2 = atan2l(pts[i + 1].y, pts[i + 1].x);
            if (a1 < 0) a1 += 2 * PI;
            if (a2 < 0) a2 += 2 * PI;
            assert(a1 <= a2 + 1e-12L);
        }
        Point a{1, 2}, b{5, 4}, p{2, 7};
        Point q = reflect(p, a, b);
        assert(fabsl(point_line_distance(p, a, b) - point_line_distance(q, a, b)) < 1e-10L);
        assert(fabsl(cross(b - a, (p + q) * 0.5L - a)) < 1e-10L);
        assert(fabsl(dot(b - a, q - p)) < 1e-10L);
        vector<Point> rect = {{0, 0}, {4, 0}, {4, 2}, {0, 2}};
        assert(fabsl(polygon_area(rect) - 8.0L) < 1e-10L);
        Point cen = polygon_centroid(rect);
        assert(fabsl(cen.x - 2.0L) < 1e-10L && fabsl(cen.y - 1.0L) < 1e-10L);
    }

    // 2. int-point.cpp vs floating-point geometry
    for (int tc = 0; tc < 150; ++tc) {
        int n = 1 + rng() % 18;
        vector<IntGeo::Pt> ip(n);
        vector<Point> fp(n);
        for (int i = 0; i < n; ++i) {
            ip[i] = {ri(-20, 20), ri(-20, 20)};
            fp[i] = {(ld)ip[i].x, (ld)ip[i].y};
        }
        auto ih = IntGeo::int_convex_hull(ip);
        auto fh = convex_hull(fp);
        assert(ih.size() == fh.size());
        for (int i = 0; i < (int)ih.size(); ++i)
            assert(ih[i].x == (ll)llround(fh[i].x) && ih[i].y == (ll)llround(fh[i].y));
        if (n >= 4)
            assert(IntGeo::seg_inter(ip[0], ip[1], ip[2], ip[3]) ==
                   segments_intersect(fp[0], fp[1], fp[2], fp[3]));
    }
    // Large coordinate i128 overflow check
    {
        IntGeo::Pt a{0, 0}, b{1000000000LL, 1000000000LL};
        IntGeo::Pt c{0, 1000000000LL}, d{1000000000LL, 0};
        assert(IntGeo::seg_inter(a, b, c, d));
        assert(IntGeo::cross(b - a, c - a) == i128(1000000000LL) * 1000000000LL);
    }

    // 3. convex-query.cpp & min-bounding-box.cpp vs brute force
    assert(point_in_convex({0, 0}, {}) == -1);
    assert(point_in_convex({1, 2}, {{1, 2}}) == 0);
    assert(point_in_convex({1, 3}, {{1, 2}}) == -1);
    assert(point_in_convex({1, 1}, {{0, 0}, {2, 2}}) == 0);
    assert(point_in_convex({3, 3}, {{0, 0}, {2, 2}}) == -1);
    for (int tc = 0; tc < 120; ++tc) {
        int n = 3 + rng() % 20;
        vector<Point> pts(n);
        for (auto& p : pts) p = {(ld)ri(-15, 15), (ld)ri(-15, 15)};
        auto h = convex_hull(pts);
        int m = (int)h.size();
        // point_in_convex vs point_in_polygon
        for (int q = 0; q < 25; ++q) {
            Point pt = {(ld)ri(-18, 18), (ld)ri(-18, 18)};
            if (q < m) pt = h[q];
            else if (q < 2 * m) pt = (h[q - m] + h[(q - m + 1) % m]) * 0.5L;
            assert(point_in_convex(pt, h) == point_in_polygon(pt, h));
        }
        // convex_extreme vs O(m) brute force
        for (int q = 0; q < 20; ++q) {
            Point dir = {(ld)ri(-10, 10), (ld)ri(-10, 10)};
            if (q < m) dir = h[(q + 1) % m] - h[q];
            else if (q < 2 * m) dir = perp(h[(q - m + 1) % m] - h[q - m]);
            if (sgn(norm2(dir)) == 0) continue;
            int idx = convex_extreme(h, dir);
            ld best = -1e30L;
            for (auto& p : h) best = max(best, dot(p, dir));
            assert(fabsl(dot(h[idx], dir) - best) < 1e-8L);
        }
        // convex_tangents vs O(m) brute force
        for (int q = 0; q < 20; ++q) {
            Point pt = {(ld)ri(-25, 25), (ld)ri(-25, 25)};
            auto [rt, lt] = convex_tangents(h, pt);
            if (m < 2 || point_in_convex(pt, h) >= 0) {
                assert(rt == -1 && lt == -1);
            } else {
                for (int k = 0; k < m; ++k) {
                    assert(sgn(cross(h[rt] - pt, h[k] - pt)) >= 0);
                    assert(sgn(cross(h[lt] - pt, h[k] - pt)) <= 0);
                }
            }
        }
        // min_bounding_box vs O(m^2) brute force
        auto [area, perim] = min_bounding_box(h);
        if (m >= 3) {
            ld ba = 1e30L, bp = 1e30L;
            for (int i = 0; i < m; ++i) {
                Point u = h[(i + 1) % m] - h[i];
                u = u / length(u);
                Point v = perp(u);
                ld l0 = 1e30L, r0 = -1e30L, b0 = 1e30L, t0 = -1e30L;
                for (auto& p : h) {
                    ld x = dot(p, u), y = dot(p, v);
                    l0 = min(l0, x), r0 = max(r0, x);
                    b0 = min(b0, y), t0 = max(t0, y);
                }
                ba = min(ba, (r0 - l0) * (t0 - b0));
                bp = min(bp, 2 * ((r0 - l0) + (t0 - b0)));
            }
            assert(fabsl(area - ba) < 1e-7L && fabsl(perim - bp) < 1e-7L);
        }
    }

    // 4. dynamic-hull.cpp vs static int_convex_hull
    for (int tc = 0; tc < 50; ++tc) {
        DynHull::init();
        vector<IntGeo::Pt> added;
        int steps = 1 + rng() % 25;
        for (int s = 0; s < steps; ++s) {
            ll x = ri(-12, 12), y = ri(-12, 12);
            DynHull::add(x, y);
            added.push_back({x, y});
            auto h = IntGeo::int_convex_hull(added);
            i128 a2 = 0;
            for (int i = 0; i < (int)h.size(); ++i)
                a2 += IntGeo::cross(h[i], h[(i + 1) % h.size()]);
            assert(DynHull::area2() == a2);
            vector<Point> hf;
            for (auto& p : h) hf.push_back({(ld)p.x, (ld)p.y});
            for (int q = 0; q < 10; ++q) {
                ll qx = ri(-14, 14), qy = ri(-14, 14);
                bool expected = (point_in_convex({(ld)qx, (ld)qy}, hf) >= 0);
                assert(DynHull::inside(qx, qy) == expected);
            }
        }
    }

    // 5. circle-area-tangents.cpp & circle-union.cpp
    {
        Circle c1{{0, 0}, 3}, c2{{5, 0}, 2}; // externally tangent
        assert(fabsl(circle_circle_area(c1, c2)) < 1e-10L);
        assert(circle_circle_tangents(c1, c2).size() == 3);
        Circle c3{{1, 0}, 2}; // internally tangent to c1
        assert(fabsl(circle_circle_area(c1, c3) - PI * 4) < 1e-10L);
        assert(circle_circle_tangents(c1, c3).size() == 1);
        Circle c4{{10, 0}, 2}; // disjoint
        assert(circle_circle_tangents(c1, c4).size() == 4);
        Circle c5{{2, 0}, 2}; // intersecting
        auto ts = circle_circle_tangents(c1, c5);
        assert(ts.size() == 2);
        for (auto [pa, pb] : ts) {
            assert(fabsl(length(pa - c1.o) - c1.r) < 1e-9L);
            assert(fabsl(length(pb - c5.o) - c5.r) < 1e-9L);
            assert(fabsl(dot(pa - c1.o, pb - pa)) < 1e-9L);
            assert(fabsl(dot(pb - c5.o, pb - pa)) < 1e-9L);
        }
        // circle_circle_area vs circle_union_area for 2 circles
        for (int tc = 0; tc < 30; ++tc) {
            Circle a{{(ld)ri(-5, 5), (ld)ri(-5, 5)}, (ld)ri(1, 6)};
            Circle b{{(ld)ri(-5, 5), (ld)ri(-5, 5)}, (ld)ri(1, 6)};
            ld u = circle_union_area({a, b});
            ld inter = circle_circle_area(a, b);
            assert(fabsl(u + inter - PI * (a.r * a.r + b.r * b.r)) < 1e-8L);
        }
        // circle_polygon_area: circle inside square, square inside circle, quadrant
        vector<Point> sq = {{0, 0}, {4, 0}, {4, 4}, {0, 4}};
        assert(fabsl(circle_polygon_area({{2, 2}, 1}, sq) - PI) < 1e-9L);
        assert(fabsl(circle_polygon_area({{2, 2}, 10}, sq) - 16.0L) < 1e-9L);
        assert(fabsl(circle_polygon_area({{0, 0}, 2}, sq) - PI) < 1e-9L);
        // Multi-circle union with duplicates, contained, and 3-circle inclusion-exclusion
        Circle u1{{0, 0}, 2}, u2{{2, 0}, 2}, u3{{1, 0}, 0.5L};
        ld expected_u = PI * 8 - circle_circle_area(u1, u2);
        assert(fabsl(circle_union_area({u1, u2, u3, u1}) - expected_u) < 1e-8L);
        // 3 mutually intersecting circles vs dense grid integration
        vector<Circle> cs = {{{0, 0}, 2}, {{1.5L, 0}, 2}, {{0.75L, 1.3L}, 2}};
        ld exact_u = circle_union_area(cs);
        int hits = 0, G = 400;
        ld lo = -3.0L, hi = 4.5L, step = (hi - lo) / G;
        for (int i = 0; i < G; ++i)
            for (int j = 0; j < G; ++j) {
                Point p{lo + (i + 0.5L) * step, lo + (j + 0.5L) * step};
                for (auto& c : cs)
                    if (norm2(p - c.o) <= c.r * c.r) {
                        ++hits;
                        break;
                    }
            }
        ld approx_u = (ld)hits * step * step;
        assert(fabsl(exact_u - approx_u) < 0.08L);
    }

    // 6. segments-any-intersect.cpp vs O(n^2) brute force
    for (int tc = 0; tc < 200; ++tc) {
        int n = 2 + rng() % 14;
        vector<pair<Point, Point>> segs(n);
        for (auto& [a, b] : segs) {
            a = {(ld)ri(-20, 20), (ld)ri(-20, 20)};
            b = {a.x + ri(-5, 5), a.y + ri(-5, 5)};
        }
        bool brute = false;
        for (int i = 0; i < n && !brute; ++i)
            for (int j = i + 1; j < n && !brute; ++j)
                if (segments_intersect(segs[i].first, segs[i].second, segs[j].first,
                                       segs[j].second))
                    brute = true;
        auto [u, v] = any_segments_intersect(segs);
        if (!brute) {
            assert(u == -1 && v == -1);
        } else {
            assert(u >= 0 && v >= 0 && u != v);
            assert(segments_intersect(segs[u].first, segs[u].second, segs[v].first,
                                      segs[v].second));
        }
    }

    // 7. planar-dual.cpp on 3x3 grid + multi-test reset
    for (int rep = 0; rep < 2; ++rep) {
        PlanarDual::init(9);
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c) PlanarDual::p[r * 3 + c + 1] = {(ld)c, (ld)r};
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c) {
                int id = r * 3 + c + 1;
                if (c + 1 < 3) PlanarDual::add_edge(id, id + 1);
                if (r + 1 < 3) PlanarDual::add_edge(id, id + 3);
            }
        PlanarDual::build(9);
        assert(PlanarDual::fcnt == 5); // 4 interior unit squares + 1 outer face
        int neg = 0;
        ld sum_a2 = 0;
        for (int f = 0; f < PlanarDual::fcnt; ++f) {
            sum_a2 += PlanarDual::area2[f];
            if (PlanarDual::area2[f] < 0) {
                ++neg;
                assert(fabsl(PlanarDual::area2[f] + 8.0L) < 1e-9L);
            } else {
                assert(fabsl(PlanarDual::area2[f] - 2.0L) < 1e-9L);
            }
        }
        assert(neg == 1 && fabsl(sum_a2) < 1e-9L);
    }

    // 8. delaunay.cpp: empty-circle property + total area == hull area
    for (int tc = 0; tc < 35; ++tc) {
        vector<Point> pts;
        if (tc == 0) { // cocircular 4x4 grid
            for (int x = 0; x < 4; ++x)
                for (int y = 0; y < 4; ++y) pts.push_back({(ld)x, (ld)y});
        } else {
            int n = 4 + rng() % 18;
            set<pair<int, int>> used;
            while ((int)pts.size() < n) {
                int x = ri(-20, 20), y = ri(-20, 20);
                if (used.insert({x, y}).second) pts.push_back({(ld)x, (ld)y});
            }
        }
        auto tris = delaunay(pts);
        ld area = 0;
        for (auto [a, b, c] : tris) {
            ld cr = cross(pts[b] - pts[a], pts[c] - pts[a]);
            assert(sgn(cr) > 0);
            area += cr * 0.5L;
            for (int k = 0; k < (int)pts.size(); ++k)
                if (k != a && k != b && k != c)
                    assert(sgn(incircle(pts[a], pts[b], pts[c], pts[k])) <= 0);
        }
        assert(fabsl(area - polygon_area(convex_hull(pts))) < 1e-6L);
    }

    // 9. geometry-3d-ops.cpp
    {
        P3 r = rotate3({1, 0, 0}, {0, 0, 2}, PI / 2);
        assert(len3(r - P3{0, 1, 0}) < 1e-10L);
        P3 p{1, 2, 3}, ax{1, 1, 1};
        P3 p3 = rotate3(rotate3(rotate3(p, ax, 2 * PI / 3), ax, 2 * PI / 3), ax, 2 * PI / 3);
        assert(len3(p3 - p) < 1e-10L);

        auto lp = line_plane_inter({0, 0, 5}, {1, 2, -1}, {0, 0, 0}, {0, 0, 1});
        assert(lp && len3(*lp - P3{5, 10, 0}) < 1e-10L);
        assert(!line_plane_inter({0, 0, 5}, {1, 2, 0}, {0, 0, 0}, {0, 0, 1}));

        for (int tc = 0; tc < 40; ++tc) {
            P3 p1{(ld)ri(-5, 5), (ld)ri(-5, 5), (ld)ri(-5, 5)};
            P3 n1{(ld)ri(-5, 5), (ld)ri(-5, 5), (ld)ri(-5, 5)};
            P3 p2{(ld)ri(-5, 5), (ld)ri(-5, 5), (ld)ri(-5, 5)};
            P3 n2{(ld)ri(-5, 5), (ld)ri(-5, 5), (ld)ri(-5, 5)};
            if (sgn(len3(n1)) == 0 || sgn(len3(n2)) == 0) continue;
            auto pp = plane_plane_inter(p1, n1, p2, n2);
            if (sgn(len3(cross3(n1, n2))) == 0) {
                assert(!pp);
            } else {
                assert(pp);
                auto [pt, dir] = *pp;
                assert(fabsl(dot3(pt - p1, n1)) < 1e-8L && fabsl(dot3(dir, n1)) < 1e-8L);
                assert(fabsl(dot3(pt - p2, n2)) < 1e-8L && fabsl(dot3(dir, n2)) < 1e-8L);
            }
        }
        assert(fabsl(dist_line_line_3d({0, 0, 0}, {1, 0, 0}, {0, 0, 3}, {0, 1, 0}) - 3.0L) <
               1e-10L);
        assert(fabsl(dist_seg_seg_3d({0, 0, 0}, {1, 0, 0}, {0, 1, 3}, {0, 2, 3}) -
                     sqrtl(10.0L)) < 1e-10L);
        assert(fabsl(dist_seg_seg_3d({-1, 0, 0}, {1, 0, 0}, {0, -1, 3}, {0, 1, 3}) - 3.0L) <
               1e-10L);
        // Spherical geometry
        P3 np = sphere_pos(PI / 2, 0, 10), eq = sphere_pos(0, 0, 10);
        assert(fabsl(sphere_dist(np, eq, 10) - 5 * PI) < 1e-10L);
        ld oct_area = sphere_tri_area({1, 0, 0}, {0, 1, 0}, {0, 0, 1}, 2);
        assert(fabsl(oct_area - 2 * PI) < 1e-10L);
    }

    // 10. Regression counterexamples across advanced geometry templates
    {
        // int-point.cpp: large coordinates without ll subtraction overflow
        ll M = 4500000000000000000LL;
        assert(IntGeo::seg_inter({-M, 0}, {M, 0}, {0, -M}, {0, M}));
        assert(IntGeo::int_convex_hull({{-M, 0}, {M, 0}, {0, M}, {0, 0}}).size() == 3);

        // convex-query.cpp & min-bounding-box.cpp
        vector<Point> sq1 = {{0, 0}, {1, 0}, {1, 1}, {0, 1}};
        int ex = convex_extreme(sq1, {0, 1e-13L});
        assert(ex == 2 || ex == 3);
        vector<Point> sq_sm = {{0, 0}, {1e-7L, 0}, {1e-7L, 1e-7L}, {0, 1e-7L}};
        auto [rt_sm, lt_sm] = convex_tangents(sq_sm, {-1e-7L, 0.5e-7L});
        assert(rt_sm == 0 && lt_sm == 3);
        auto h5 = convex_hull({{0, 0}, {1e-4L, 0}, {1, 1e-6L}, {1 + 1e-9L, 1e-6L + 5e-9L}, {0, 10}});
        auto [a5, p5] = min_bounding_box(h5);
        assert(a5 >= 9.99L);
        int Nc = 20000;
        vector<Point> circ(Nc);
        for (int i = 0; i < Nc; ++i) circ[i] = {cosl(2 * PI * i / Nc), sinl(2 * PI * i / Nc)};
        auto [ca, cp] = min_bounding_box(circ);
        assert(fabsl(ca - 4.0L) < 1e-4L && fabsl(cp - 8.0L) < 1e-4L);

        // dynamic-hull.cpp: large y without ll addition overflow
        DynHull::init();
        ll Y = 5000000000000000000LL;
        DynHull::add(0, 0);
        DynHull::add(1, 0);
        DynHull::add(0, Y);
        DynHull::add(1, Y);
        assert(DynHull::area2() == i128(Y) * 2);

        // circle-area-tangents.cpp: zero radius, small d, nested small, large tangent, small circle-poly
        assert(circle_circle_tangents({{0, 0}, 1}, {{2, 0}, 0}).size() == 2);
        assert(circle_circle_tangents({{0, 0}, 0}, {{2, 0}, 0}).size() == 1);
        assert(circle_circle_tangents({{0, 0}, 1}, {{5e-7L, 0}, 1}).size() == 2);
        assert(circle_circle_tangents({{0, 0}, 1e-6L}, {{2e-6L, 0}, 3.1e-6L}).empty());
        assert(circle_circle_tangents({{0, 0}, 1000}, {{2000 - 1e-14L, 0}, 1000}).size() == 3);
        vector<Point> sq_m = {{-5e-4L, -5e-4L}, {5e-4L, -5e-4L}, {5e-4L, 5e-4L}, {-5e-4L, 5e-4L}};
        ld cpa = circle_polygon_area({{0, 0}, 6e-4L}, sq_m);
        assert(cpa > 9e-7L && cpa < 9.7e-7L);
        ld cpa_sm = circle_polygon_area({{0, 0}, 1e-7L}, {{-2, 1e-10L}, {2, 1e-10L}, {0, 2}});
        assert(cpa_sm <= PI * 1e-14L + 1e-20L);

        // segments-any-intersect.cpp: near-vertical segment
        auto nv = any_segments_intersect(
            {{{0, 0}, {1e-13L, 1000}}, {{0.5e-13L, 800}, {1, 800}}, {{0.4e-13L, 100}, {1, 100}}});
        assert(nv.first != -1 && nv.second != -1);

        // planar-dual.cpp: tree/path face has area2 == 0
        PlanarDual::init(3);
        PlanarDual::p[1] = {0, 0}, PlanarDual::p[2] = {1, 0}, PlanarDual::p[3] = {2, 0};
        PlanarDual::add_edge(1, 2), PlanarDual::add_edge(2, 3);
        PlanarDual::build(3);
        assert(PlanarDual::fcnt == 1 && fabsl(PlanarDual::area2[0]) < EPS);

        // delaunay.cpp: skinny hull triangles, cocircular R=100/1e4, small 1e-4 quad, collinear
        for (vector<Point> dp : vector<vector<Point>>{
                 {{0, 0}, {200, 0}, {100, 1}, {100, 200}},
                 {{0, 0}, {10000, 0}, {5000, 1}, {5000, 10000}},
                 {{0, 0}, {2e-4L, 0}, {1e-4L, 2e-4L}, {1e-4L, 0.5e-4L}},
             }) {
            auto dt = delaunay(dp);
            ld sa = 0;
            for (auto [a, b, c] : dt) {
                ld cr = cross(dp[b] - dp[a], dp[c] - dp[a]);
                assert(cr > 0);
                sa += cr * 0.5L;
            }
            assert(fabsl(sa - polygon_area(convex_hull(dp))) < 1e-6L * max(1.0L, sa));
        }
        assert(delaunay({{0, 0}, {1, 0}, {2, 0}, {3, 0}}).empty());
        for (ld R : {100.0L, 10000.0L}) {
            vector<Point> pc(20);
            for (int i = 0; i < 20; ++i) pc[i] = {R * cosl(2 * PI * i / 20), R * sinl(2 * PI * i / 20)};
            auto dt = delaunay(pc);
            assert(dt.size() == 18);
            ld sa = 0;
            for (auto [a, b, c] : dt) {
                ld cr = cross(pc[b] - pc[a], pc[c] - pc[a]);
                assert(cr > 0);
                sa += cr * 0.5L;
            }
            assert(fabsl(sa - polygon_area(convex_hull(pc))) < 1e-5L * sa);
        }

        // geometry-3d-ops.cpp: small normals, short/small-angle 3D segments, degenerate sphere tri, zero axis
        assert(plane_plane_inter({0, 0, 0}, {1e-3L, 0, 0}, {0, 0, 0}, {0, 1e-3L, 0}).has_value());
        assert(fabsl(dist_point_seg_3d({5e-7L, 0, 0}, {0, 0, 0}, {5e-7L, 0, 0})) < EPS);
        assert(fabsl(dist_seg_seg_3d({-5e-4L, 0, 0}, {5e-4L, 0, 0},
                                     {0, -5e-4L, 1e-5L}, {0, 5e-4L, 1e-5L}) - 1e-5L) < EPS);
        assert(fabsl(dist_seg_seg_3d({-1, 0, 0}, {1, 0, 0}, {-1, -2e-7L, 0}, {1, 2e-7L, 0})) < EPS);
        assert(sphere_tri_area({1, 0, 0}, {1, 0, 0}, {0, 1, 0}, 2) == 0);
        assert(sphere_tri_area({1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, 2) == 0);
        P3 zp = rotate3({1, 2, 3}, {0, 0, 0}, 1.0L);
        assert(len3(zp - P3{1, 2, 3}) < EPS);
    }
}
