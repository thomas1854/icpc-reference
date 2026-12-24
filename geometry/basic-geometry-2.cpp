struct Point {
    double x, y;
};

// Calculates Euclidean distance between two points.
// Example: dist({0, 0}, {3, 4}) = 5.
double point_distance(Point p1, Point p2) {
    return hypot(p1.x - p2.x, p1.y - p2.y);
}

// Calculates the dot product of vectors AB and AC.
// Used to determine projection and angles.
//
// Example:
// A = (0, 0), B = (2, 0), C = (1, 1)
// AB . AC = 2 * 1 + 0 * 1 = 2.
double dot_product(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}

// Calculates the cross product of vectors AB and AC.
// Determines the orientation of three points:
//
// Positive -> Counterclockwise.
// Negative -> Clockwise.
// Zero     -> Collinear.
//
// Example:
// A = (0, 0), B = (2, 0), C = (1, 1) -> Positive.
double cross_product(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// Returns the sign of a floating-point number.
// Uses EPS to handle precision errors.
//
// Returns:
//  1 -> Positive.
// -1 -> Negative.
//  0 -> Approximately zero.
//
// Example: sign(0.0000000001) = 0.
int get_sign(double x) {
    if (x > 1e-9) return 1;
    if (x < -1e-9) return -1;
    return 0;
}

// Checks whether point P lies inside the bounding box of segment AB.
// Assumes P is already collinear with A and B.
//
// Example:
// A = (0, 0), B = (5, 0), P = (3, 0) -> true.
// A = (0, 0), B = (5, 0), P = (6, 0) -> false.
bool is_on_segment(Point p, Point a, Point b) {
    return p.x >= min(a.x, b.x) - 1e-9 && p.x <= max(a.x, b.x) + 1e-9 &&
           p.y >= min(a.y, b.y) - 1e-9 && p.y <= max(a.y, b.y) + 1e-9;
}

// Checks whether two line segments AB and CD intersect.
// Handles proper intersections, touching endpoints, and overlapping segments.
//
// Example:
// AB: (0, 0) -> (4, 4)
// CD: (0, 4) -> (4, 0)
// Result: true (they intersect at (2, 2)).
bool segments_intersect(Point a, Point b, Point c, Point d) {
    int cp1 = get_sign(cross_product(a, b, c));
    int cp2 = get_sign(cross_product(a, b, d));
    int cp3 = get_sign(cross_product(c, d, a));
    int cp4 = get_sign(cross_product(c, d, b));

    // Segments intersect if their endpoints lie on opposite sides
    // of each other's supporting lines.
    if (cp1 != cp2 && cp3 != cp4 && cp1 != 0 && cp3 != 0) return true;

    // Handle collinear points that lie inside the other segment.
    if (cp1 == 0 && is_on_segment(c, a, b)) return true;
    if (cp2 == 0 && is_on_segment(d, a, b)) return true;
    if (cp3 == 0 && is_on_segment(a, c, d)) return true;
    if (cp4 == 0 && is_on_segment(b, c, d)) return true;

    return false;
}

// Calculates the minimum distance between point P and segment AB.
//
// Cases:
// 1. A == B: distance from P to A.
// 2. Projection of P is before A: distance from P to A.
// 3. Projection of P is after B: distance from P to B.
// 4. Projection lies inside AB: perpendicular distance.
//
// Example:
// P = (2, 3), A = (0, 0), B = (4, 0)
// Projection = (2, 0), distance = 3.
double point_to_segment_distance(Point p, Point a, Point b) {
    // Handle a degenerate segment (A and B are the same point).
    if (point_distance(a, b) < 1e-9) return point_distance(p, a);

    // Projection of P is before A.
    if (dot_product(a, b, p) <= 0) return point_distance(p, a);

    // Projection of P is after B.
    if (dot_product(b, a, p) <= 0) return point_distance(p, b);

    // Projection lies inside AB.
    // Perpendicular distance = |cross product| / segment length.
    return abs(cross_product(a, b, p)) / point_distance(a, b);
}

// Calculates the minimum distance between two segments AB and CD.
//
// If they intersect or touch, the answer is zero.
// Otherwise, calculate the four endpoint-to-segment distances
// and take their minimum.
//
// Example:
// AB: (0, 0) -> (4, 0)
// CD: (0, 3) -> (4, 3)
// Result: 3.
double segment_to_segment_distance(Point a, Point b, Point c, Point d) {
    if (segments_intersect(a, b, c, d)) return 0.0;

    return min({
        point_to_segment_distance(c, a, b),
        point_to_segment_distance(d, a, b),
        point_to_segment_distance(a, c, d),
        point_to_segment_distance(b, c, d)
    });
}

// Represents a line segment using its two endpoints.
struct Segment {
    Point a, b;
};