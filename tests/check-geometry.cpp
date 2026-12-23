#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/06-geometry/point.cpp"
#include "templates/06-geometry/segment.cpp"
#include "templates/06-geometry/polygon.cpp"
#include "templates/06-geometry/convex-hull.cpp"
#include "templates/06-geometry/closest-pair.cpp"
#include "templates/06-geometry/closest-pair-sweep.cpp"
#include "templates/06-geometry/rotating-calipers.cpp"
#include "templates/06-geometry/convex-distance.cpp"
#include "templates/06-geometry/minimum-enclosing-circle.cpp"
#include "templates/06-geometry/rectangle-union.cpp"
#include "templates/06-geometry/half-plane-clip.cpp"
#include "templates/06-geometry/incircle.cpp"
#include "templates/06-geometry/inversion.cpp"
#include "templates/06-geometry/pick.cpp"
#include "templates/06-geometry/rational.cpp"

int main() {
    mt19937 rng(601);
    for (int trial = 0; trial < 250; ++trial) {
        vector<Point> points(2 + rng() % 9);
        for (auto& p : points) p = {ld(rng() % 11), ld(rng() % 11)};
        ld nearest = 1e9, farthest = 0, radius = 1e9;
        auto consider = [&](Circle c) {
            for (Point p : points)
                if (outside(c, p)) return;
            radius = min(radius, c.r);
        };
        for (size_t i = 0; i < points.size(); ++i) {
            Point a = points[i];
            consider({a, 0});
            for (size_t j = i + 1; j < points.size(); ++j) {
                Point b = points[j];
                ld distance = norm2(a - b);
                nearest = min(nearest, distance);
                farthest = max(farthest, distance);
                consider(diameter_circle(a, b));
                for (size_t k = j + 1; k < points.size(); ++k)
                    consider(through_three(a, b, points[k]));
            }
        }
        auto hull = convex_hull(points);
        assert(closest_pair2(points) == nearest);
        assert(closest_pair2_sweep(points) == nearest);
        assert(convex_diameter2(hull) == farthest);
        Circle actual = smallest_circle(points);
        assert(fabsl(actual.r - radius) < EPS);
        for (Point p : points) assert(!outside(actual, p));

        vector<Rect> rectangles;
        bool covered[8][8]{};
        for (int j = 0; j < 8; ++j) {
            int x = rng() % 8, y = rng() % 8;
            int right = x + 1 + rng() % (8 - x), top = y + 1 + rng() % (8 - y);
            rectangles.push_back({x, y, right, top});
            for (int i = x; i < right; ++i)
                for (int k = y; k < top; ++k) covered[i][k] = true;
        }
        int area = 0;
        for (auto& row : covered) area += count(row, row + 8, true);
        assert(rectangle_union(rectangles) == area);
    }
    Point a{0, 0}, b{4, 0}, c{4, 4}, d{0, 4};
    vector<Point> square{a, b, c, d};
    assert(segments_intersect(a, c, b, d));
    assert(!segments_intersect(a, b, c, d));
    assert(on_segment({2, 0}, a, b));
    auto midpoint = line_intersection(a, c - a, b, d - b);
    assert(midpoint && midpoint->x == 2 && midpoint->y == 2);
    assert(point_segment_distance({5, 0}, a, b) == 1);
    assert(point_in_polygon({2, 2}, square) == 1);
    assert(point_in_polygon({5, 2}, square) == -1);
    auto clipped = clip_left(square, {2, 0}, {2, 4});
    ld area2 = 0;
    for (size_t i = 0; i < clipped.size(); ++i)
        area2 += cross(clipped[i], clipped[(i + 1) % clipped.size()]);
    assert(area2 == 16 && clip_left(square, a, c).size() == 3);
    assert(incircle(a, b, c, {2, 2}) > 0 && incircle(a, b, c, d) == 0);
    assert(invert_point(b, a, 4).x == 1);
    auto [inside, boundary] = lattice_polygon({{0, 0}, {4, 0}, {4, 4}, {0, 4}});
    assert(inside == 9 && boundary == 16);
    assert((Rat(1, 2) + Rat(1, 3) == Rat(5, 6)));
    assert((Rat(2, 3) / Rat(-4, 5) == Rat(-5, 6)));

    // Degenerate convex hulls: single point, duplicates, all collinear
    assert(convex_hull({{3, 4}}).size() == 1);
    assert(convex_hull({{3, 4}, {3, 4}, {3, 4}}).size() == 1);
    assert(convex_hull({{0, 0}, {1, 1}, {2, 2}, {3, 3}}).size() == 2);

    // Randomized segments_intersect, line_intersection, point_segment_distance
    for (int tc = 0; tc < 200; ++tc) {
        auto rp = [&]() { return Point{ld(int(rng() % 9) - 4), ld(int(rng() % 9) - 4)}; };
        Point p1 = rp(), p2 = rp(), p3 = rp(), p4 = rp();
        bool inter = segments_intersect(p1, p2, p3, p4);
        assert(inter == segments_intersect(p3, p4, p1, p2));
        assert(inter == segments_intersect(p2, p1, p4, p3));
        Point v = p2 - p1, w = p4 - p3;
        auto li = line_intersection(p1, v, p3, w);
        if (sgn(cross(v, w)) == 0) {
            assert(!li.has_value());
        } else {
            assert(li.has_value());
            assert(sgn(cross(v, *li - p1)) == 0 && sgn(cross(w, *li - p3)) == 0);
            assert(inter == (on_segment(*li, p1, p2) && on_segment(*li, p3, p4)));
        }
        Point q = rp();
        ld d_seg = point_segment_distance(q, p1, p2);
        assert(d_seg <= length(q - p1) + EPS && d_seg <= length(q - p2) + EPS);
        if (sgn(norm2(v)) > 0) {
            Point pr = projection(q, p1, p2);
            assert(sgn(dot(q - pr, v)) == 0);
            if (on_segment(pr, p1, p2)) assert(fabsl(d_seg - length(q - pr)) < EPS);
            else assert(fabsl(d_seg - min(length(q - p1), length(q - p2))) < EPS);
        }
    }

    // Randomized star-shaped simple lattice polygons: point_in_polygon vs Pick's theorem
    for (int tc = 0; tc < 60; ++tc) {
        // Generate distinct rays around origin to guarantee a simple (often non-convex) polygon
        vector<pair<ll, ll>> pts;
        for (int i = 0; i < 12; ++i) {
            ll x = int(rng() % 13) - 6, y = int(rng() % 13) - 6;
            if (x == 0 && y == 0) continue;
            bool dup_ray = false;
            for (auto [ox, oy] : pts)
                if (x * oy == y * ox && x * ox + y * oy > 0) dup_ray = true;
            if (!dup_ray) pts.emplace_back(x, y);
        }
        if (pts.size() < 3) continue;
        sort(pts.begin(), pts.end(), [](auto a, auto b) {
            bool ha = (a.second > 0 || (a.second == 0 && a.first > 0));
            bool hb = (b.second > 0 || (b.second == 0 && b.first > 0));
            if (ha != hb) return ha > hb;
            return a.first * b.second - a.second * b.first > 0;
        });
        vector<Point> poly;
        vector<IPoint> ipoly;
        for (auto [x, y] : pts) poly.push_back({(ld)x, (ld)y}), ipoly.push_back({x, y});
        ll cnt_in = 0, cnt_bd = 0;
        for (int x = -7; x <= 7; ++x)
            for (int y = -7; y <= 7; ++y) {
                int r = point_in_polygon({(ld)x, (ld)y}, poly);
                if (r == 1) ++cnt_in;
                else if (r == 0) ++cnt_bd;
            }
        auto [pi_in, pi_bd] = lattice_polygon(ipoly);
        assert(cnt_in == pi_in && cnt_bd == pi_bd);
    }

    // Randomized Rat arithmetic vs long double
    for (int tc = 0; tc < 200; ++tc) {
        ll a = int(rng() % 41) - 20, b = 1 + int(rng() % 20);
        ll c = int(rng() % 41) - 20, d = 1 + int(rng() % 20);
        if (rng() % 2) b = -b;
        if (rng() % 2) d = -d;
        Rat r1(a, b), r2(c, d);
        auto to_ld = [](Rat r) { return (ld)r.p / (ld)r.q; };
        assert(r1.q > 0 && r2.q > 0);
        assert(fabsl(to_ld(r1 + r2) - (to_ld(r1) + to_ld(r2))) < 1e-12L);
        assert(fabsl(to_ld(r1 - r2) - (to_ld(r1) - to_ld(r2))) < 1e-12L);
        assert(fabsl(to_ld(r1 * r2) - (to_ld(r1) * to_ld(r2))) < 1e-12L);
        if (c != 0) assert(fabsl(to_ld(r1 / r2) - (to_ld(r1) / to_ld(r2))) < 1e-12L);
        assert((r1 < r2) == ((__int128)r1.p * r2.q < (__int128)r2.p * r1.q));
    }

    // Two-convex-hull rotating calipers: max distance^2 & min distance
    auto brute_max2 = [](const vector<Point>& A, const vector<Point>& B) -> ld {
        if (A.empty() || B.empty()) return -1;
        ld best = 0;
        for (Point p : A)
            for (Point q : B) best = max(best, norm2(p - q));
        return best;
    };
    auto brute_min = [](const vector<Point>& A, const vector<Point>& B) -> ld {
        if (A.empty() || B.empty()) return -1;
        if (A.size() >= 3)
            for (Point q : B)
                if (point_in_polygon(q, A) >= 0) return 0;
        if (B.size() >= 3)
            for (Point p : A)
                if (point_in_polygon(p, B) >= 0) return 0;
        ld best = numeric_limits<ld>::infinity();
        int na = (int)A.size(), nb = (int)B.size();
        for (int i = 0; i < na; ++i)
            for (int j = 0; j < nb; ++j)
                best = min(best, seg_dist(A[i], A[(i + 1) % na], B[j], B[(j + 1) % nb]));
        return best;
    };

    // Empty & degenerate cases
    assert(convex_max_dist2({}, square) == -1 && convex_min_dist({}, square) == -1);
    assert(convex_max_dist2(square, {}) == -1 && convex_min_dist(square, {}) == -1);
    // Identical convex hulls: min = 0, max2 = diameter2
    assert(fabsl(convex_min_dist(square, square)) < 1e-11L);
    assert(fabsl(convex_max_dist2(square, square) - convex_diameter2(square)) < 1e-11L);
    // Strictly nested squares (boundaries disjoint, must return 0)
    vector<Point> inner_sq = {{1, 1}, {3, 1}, {3, 3}, {1, 3}};
    assert(fabsl(convex_min_dist(square, inner_sq)) < 1e-11L);
    assert(fabsl(convex_max_dist2(square, inner_sq) - 18.0L) < 1e-11L);
    // Crossed thin rectangles (no vertex inside the other, boundaries intersect -> 0)
    vector<Point> hbar = {{-3, -0.5L}, {3, -0.5L}, {3, 0.5L}, {-3, 0.5L}};
    vector<Point> vbar = {{-0.5L, -3}, {0.5L, -3}, {0.5L, 3}, {-0.5L, 3}};
    assert(fabsl(convex_min_dist(hbar, vbar)) < 1e-11L);
    assert(fabsl(convex_max_dist2(hbar, vbar) - brute_max2(hbar, vbar)) < 1e-11L);
    // Tip-to-tip triangles with different opening angles
    vector<Point> tri1 = {{-1, -1}, {0, 0}, {-1, 1}};
    vector<Point> tri2 = {{0.1L, 0}, {1, -2}, {1, 2}};
    assert(fabsl(convex_min_dist(tri1, tri2) - 0.1L) < 1e-11L);
    assert(fabsl(convex_max_dist2(tri1, tri2) - brute_max2(tri1, tri2)) < 1e-11L);
    // Parallel edges & boundary-touching rectangles
    vector<Point> r_left = {{0, 0}, {2, 0}, {2, 3}, {0, 3}};
    vector<Point> r_touch = {{2, 1}, {4, 1}, {4, 4}, {2, 4}};
    vector<Point> r_far = {{5, 1}, {7, 1}, {7, 4}, {5, 4}};
    assert(fabsl(convex_min_dist(r_left, r_touch)) < 1e-11L);
    assert(fabsl(convex_min_dist(r_left, r_far) - 3.0L) < 1e-11L);
    assert(fabsl(convex_max_dist2(r_left, r_far) - brute_max2(r_left, r_far)) < 1e-11L);

    // Randomized stress test: separated, overlapping, nested, and degenerate hulls
    for (int tc = 0; tc < 600; ++tc) {
        auto make_hull = [&](int ox, int oy, int max_n) {
            int k = 1 + int(rng() % max_n);
            vector<Point> pts(k);
            for (auto& p : pts)
                p = {ld(ox + int(rng() % 11) - 5), ld(oy + int(rng() % 11) - 5)};
            return convex_hull(pts);
        };
        int ox = (tc % 3 == 0) ? int(rng() % 17) - 8 : 0;
        int oy = (tc % 3 == 0) ? int(rng() % 17) - 8 : 0;
        auto A = make_hull(0, 0, tc < 150 ? 4 : 18);
        auto B = make_hull(ox, oy, tc < 150 ? 4 : 18);
        ld got_max2 = convex_max_dist2(A, B), exp_max2 = brute_max2(A, B);
        ld got_min = convex_min_dist(A, B), exp_min = brute_min(A, B);
        assert(fabsl(got_max2 - exp_max2) < 1e-9L);
        assert(fabsl(got_min - exp_min) < 1e-9L);
    }

    // clean_convex: empty, single, duplicates, collinear, CW/CCW + collinear edge points
    assert(clean_convex({}).empty());
    assert(clean_convex({{2, 3}}).size() == 1);
    assert(clean_convex({{2, 3}, {2, 3}, {2, 3}}).size() == 1);
    {
        auto seg = clean_convex({{0, 0}, {1, 1}, {3, 3}, {2, 2}, {0, 0}});
        assert(seg.size() == 2 && seg[0].x == 0 && seg[1].x == 3);
    }
    for (int tc = 0; tc < 300; ++tc) {
        int k = 1 + int(rng() % 14);
        vector<Point> pts(k);
        for (auto& p : pts) p = {ld(int(rng() % 13) - 6), ld(int(rng() % 13) - 6)};
        auto exp = convex_hull(pts);
        vector<Point> dirty;
        int m = (int)exp.size();
        for (int i = 0; i < m; ++i) {
            Point u = exp[i], v = exp[(i + 1) % m];
            int rep = 1 + int(rng() % 2);
            for (int r = 0; r < rep; ++r) dirty.push_back(u);
            if (m >= 2) {
                int mid_cnt = int(rng() % 3);
                for (int c = 1; c <= mid_cnt; ++c)
                    dirty.push_back(u + (v - u) * (ld(c) / ld(mid_cnt + 1)));
            }
        }
        if (rng() % 2) reverse(dirty.begin(), dirty.end());
        if (!dirty.empty()) {
            int shift = int(rng() % dirty.size());
            rotate(dirty.begin(), dirty.begin() + shift, dirty.end());
            if (rng() % 2) dirty.push_back(dirty.front()); // closed ring
        }
        auto got = clean_convex(dirty);
        assert(got.size() == exp.size());
        if (!got.empty()) {
            auto it = min_element(got.begin(), got.end(), lex_less);
            rotate(got.begin(), it, got.end());
            for (size_t i = 0; i < got.size(); ++i)
                assert(sgn(got[i].x - exp[i].x) == 0 && sgn(got[i].y - exp[i].y) == 0);
        }
    }

    // Minimal regression counterexamples for geometry edge cases
    {
        // segment.cpp: linear EPS for degenerate/short segments & line ops
        assert(!on_segment({5e-7L, 0}, {0, 0}, {0, 0}));
        assert(!on_segment({1e-7L, 1e-7L}, {0, 0}, {1e-7L, 0}));
        assert(fabsl(point_segment_distance({5e-7L, 0}, {0, 0}, {5e-7L, 0})) < EPS);
        assert(fabsl(point_line_distance({3, 4}, {0, 0}, {0, 0}) - 5.0L) < EPS);
        assert(fabsl(seg_dist({0, 0}, {0, 0}, {5e-7L, 0}, {5e-7L, 0}) - 5e-7L) < EPS);
        auto li_sm = line_intersection({0, 0}, {1e-7L, 0}, {1, 0}, {0, 1e-7L});
        assert(li_sm && fabsl(li_sm->x - 1) < EPS && fabsl(li_sm->y) < EPS);

        // polygon.cpp: near-horizontal edge winding consistency & large-offset centroid
        vector<Point> tri_nh = {{0, 0}, {1, 1e-13L}, {0, 1}};
        assert(point_in_polygon({-1, 0}, tri_nh) == -1);
        ld off = 1e8L;
        Point big_cen = polygon_centroid({{off, off}, {off + 2, off}, {off + 2, off + 2}, {off, off + 2}});
        assert(fabsl(big_cen.x - (off + 1)) < 1e-8L && fabsl(big_cen.y - (off + 1)) < 1e-8L);

        // convex-hull.cpp: non-adjacent near-duplicate & clean_convex short collinear sides
        auto h_nd = convex_hull({{0, 0}, {0, 10}, {1e-14L, 0}});
        assert(h_nd.size() == 2 && fabsl(h_nd[1].y - 10.0L) < EPS);
        ld d = 1e-7L;
        vector<Point> sq_col = {
            {0, 0}, {d, 0}, {1 - d, 0}, {1, 0}, {1, d}, {1, 1 - d},
            {1, 1}, {1 - d, 1}, {d, 1}, {0, 1}, {0, 1 - d}, {0, d},
        };
        assert(clean_convex(sq_col).size() == 4);

        // rotating-calipers & convex-distance: no EPS stalling on short edges / small hulls
        vector<Point> sm_ell(1000);
        for (int i = 0; i < 1000; ++i) {
            ld ang = PI / 2 + 2 * PI * i / 1000;
            sm_ell[i] = {1e-3L * cosl(ang), 1e-4L * sinl(ang)};
        }
        assert(fabsl(convex_diameter2(sm_ell) - 4e-6L) < 1e-11L);
        assert(fabsl(convex_max_dist2(sm_ell, sm_ell) - 4e-6L) < 1e-11L);
        auto B_ov = convex_hull({{0, 0}, {1, 0}, {1, 1}, {1 - 1e-10L, 1 + 5e-9L}, {0, 10}});
        auto A_ov = convex_hull({{-2, 12}, {-2, 2}, {-2 + 1e-4L, 2}, {2, 12}});
        rotate(A_ov.begin(), A_ov.begin() + 2, A_ov.end());
        assert(fabsl(convex_min_dist(A_ov, B_ov)) < EPS);

        // minimum-enclosing-circle.cpp: small/skinny acute triangles must not return +inf
        Circle c_eq = smallest_circle({{0, 0}, {5e-7L, 0}, {2.5e-7L, 2.5e-7L * sqrtl(3.0L)}});
        assert(isfinite(c_eq.r) && fabsl(c_eq.r - 5e-7L / sqrtl(3.0L)) < 1e-11L);
        Circle c_iso = smallest_circle({{0, 0}, {1e-7L, 0}, {0.5e-7L, 4e-6L}});
        assert(isfinite(c_iso.r) && c_iso.r < 3e-6L);

        // half-plane-clip.cpp: clipping 2-point segment deduplicates vertices
        auto cl_seg = clip_left({{0, 0}, {2, 0}}, {1, -1}, {1, 1});
        assert(cl_seg.size() == 2);

        // pick.cpp: degenerate n <= 2 / collinear & large coordinate difference without ll overflow
        auto [i0, b0] = lattice_polygon({});
        auto [i1, b1] = lattice_polygon({{0, 0}});
        auto [i2, b2] = lattice_polygon({{0, 0}, {4, 0}});
        auto [i3, b3] = lattice_polygon({{0, 0}, {2, 0}, {4, 0}});
        assert(i0 == 0 && b0 == 0 && i1 == 0 && b1 == 0 && i2 == 0 && b2 == 0 && i3 == 0 && b3 == 0);
        auto [ibig, bbig] = lattice_polygon({{-5000000000000000000LL, 0}, {5000000000000000000LL, 0}, {0, 2}});
        assert(bbig == i128(10000000000000000000ULL) + 4);
        assert(ibig == i128(5000000000000000000ULL) - 1);

        // rectangle-union.cpp: reversed/degenerate rectangles skipped
        assert(rectangle_union({{5, 0, 2, 3}, {0, 5, 3, 2}, {0, 0, 2, 3}}) == 6);

        // closest-pair & closest-pair-sweep: degenerate, collinear, duplicates, large coords
        assert(isinf(closest_pair2({})) && isinf(closest_pair2_sweep({})));
        assert(isinf(closest_pair2({{1, 2}})) && isinf(closest_pair2_sweep({{1, 2}})));
        assert(closest_pair2({{3, 4}, {3, 4}}) == 0 && closest_pair2_sweep({{3, 4}, {3, 4}}) == 0);
        for (int tc = 0; tc < 120; ++tc) {
            int n = 2 + int(rng() % 50);
            vector<Point> pts(n);
            for (auto& p : pts) {
                if (tc % 3 == 0) p = {0, ld(int(rng() % 201) - 100)};
                else if (tc % 3 == 1) p = {ld(int(rng() % 201) - 100), 0};
                else p = {ld(int(rng() % 2001) - 1000) / 7.0L, ld(int(rng() % 2001) - 1000) / 7.0L};
            }
            ld brute = numeric_limits<ld>::infinity();
            for (int i = 0; i < n; ++i)
                for (int j = i + 1; j < n; ++j) brute = min(brute, norm2(pts[i] - pts[j]));
            assert(fabsl(closest_pair2(pts) - brute) < 1e-12L);
            assert(fabsl(closest_pair2_sweep(pts) - brute) < 1e-12L);
        }
    }
}
