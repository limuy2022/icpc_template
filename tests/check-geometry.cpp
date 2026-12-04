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
}
