#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/06-geometry/point.cpp"
#include "templates/06-geometry/segment.cpp"
#include "templates/06-geometry/polygon.cpp"
#include "templates/06-geometry/convex-hull.cpp"
#include "templates/06-geometry/closest-pair.cpp"
#include "templates/06-geometry/rotating-calipers.cpp"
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
}
