#include <bits/stdc++.h>
using namespace std;

typedef complex<long double> point;
#define sz(a) ((int)(a).size())
#define EPS 1e-9
#define X real()
#define Y imag()
#define vec(a, b) ((b) - (a))
#define length(v) ((long double)hypot((v).Y, (v).X))
#define dot(a, b) ((conj(a) * (b)).real())
#define cross(a, b) ((conj(a) * (b)).imag())
#define same(a, b) (dot(vec(a, b), vec(a, b)) < EPS)

bool pointOnLine(const point &a, const point &b, const point &p) {
    return fabs(cross(vec(a, b), vec(a, p))) < EPS;
}

inline bool pointOnRay(point a, point b, point p) {
    return dot(vec(a, b), vec(a, p)) > -EPS && pointOnLine(a, b, p);
}

inline bool pointOnSegment(point a, point b, point p) {
    return dot(vec(a, b), vec(a, p)) > -EPS &&
           pointOnLine(a, b, p) && dot(vec(b, a), vec(b, p)) > -EPS;
}

long double pointLineDist(const point &a, const point &b, const point &p) {
    if (same(a, b))
        return hypot(a.X - p.X, a.Y - p.Y);
    return fabs(cross(vec(a, b), vec(a, p)) / length(vec(a, b)));
}

long double pointSegmentDist(const point &a, const point &b, const point &p) {
    if (dot(vec(a, b), vec(a, p)) < EPS)
        return length(vec(a, p));
    if (dot(vec(b, a), vec(b, p)) < EPS)
        return length(vec(b, p));
    return pointLineDist(a, b, p);
}

int lineLatticePointsCount(int x1, int y1, int x2, int y2) {
    return abs(std::gcd(x1 - x2, y1 - y2)) + 1;
}

long double triangleAreaBH(long double b, long double h) {
    return b * h / 2;
}

long double triangleArea2sidesAngle(long double a, long double b, long double t) {
    return fabs(a * b * sin(t) / 2);
}

long double triangleArea2anglesSide(long double t1, long double t2, long double s) {
    return fabs(s * s * sin(t1) * sin(t2) / (2 * sin(t1 + t2)));
}

long double triangleArea3sides(long double a, long double b, long double c) {
    long double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

long double triangleArea3points(const point &a, const point &b, const point &c) {
    return fabs(cross(a, b) + cross(b, c) + cross(c, a)) / 2;
}

long double cosRule(long double a, long double b, long double c) {
    long double res = (b * b + c * c - a * a) / (2 * b * c);
    if (res > 1) res = 1;
    if (res < -1) res = -1;
    return acos(res);
}

long double sinRuleAngle(long double s1, long double s2, long double a1) {
    long double res = s2 * sin(a1) / s1;
    if (res > 1) res = 1;
    if (res < -1) res = -1;
    return asin(res);
}

long double sinRuleSide(long double s1, long double a1, long double a2) {
    long double res = s1 * sin(a2) / sin(a1);
    return fabs(res);
}

long double polygonArea(const vector<point> &p) {
    long double res = 0;
    for (int i = 0; i < sz(p); i++) {
        int j = (i + 1) % sz(p);
        res += cross(p[i], p[j]);
    }
    return fabs(res) / 2;
}

point polygonCentroid(const vector<point> &polygon) {
    long double a = 0, x = 0, y = 0;
    for (int i = 0; i < (int)polygon.size(); i++) {
        int j = (i + 1) % (int)polygon.size();
        long double cr = polygon[i].X * polygon[j].Y - polygon[j].X * polygon[i].Y;
        x += (polygon[i].X + polygon[j].X) * cr;
        y += (polygon[i].Y + polygon[j].Y) * cr;
        a += cr;
    }
    a *= 0.5;
    x /= 6 * a;
    y /= 6 * a;
    return point(x, y);
}

struct Point {
    double x, y;
};

struct Circle {
    Point c;
    double r;
};

double dist(const Point &a, const Point &b) {
    return hypot(a.x - b.x, a.y - b.y);
}

Circle circleFrom2Points(const Point &a, const Point &b) {
    Point center = {(a.x + b.x) / 2.0, (a.y + b.y) / 2.0};
    double r = dist(a, b) / 2.0;
    return {center, r};
}

Circle circleFrom3Points(const Point &a, const Point &b, const Point &c) {
    double d = 2 * (a.x * (b.y - c.y) +
                    b.x * (c.y - a.y) +
                    c.x * (a.y - b.y));

    if (fabs(d) < 1e-9)
        return {{0, 0}, 1e18};

    double ux = ((a.x * a.x + a.y * a.y) * (b.y - c.y) +
                 (b.x * b.x + b.y * b.y) * (c.y - a.y) +
                 (c.x * c.x + c.y * c.y) * (a.y - b.y)) / d;

    double uy = ((a.x * a.x + a.y * a.y) * (c.x - b.x) +
                 (b.x * b.x + b.y * b.y) * (a.x - c.x) +
                 (c.x * c.x + c.y * c.y) * (b.x - a.x)) / d;

    Point center = {ux, uy};
    double r = dist(center, a);
    return {center, r};
}

bool containsAll(const Circle &c, const vector<Point> &pts) {
    for (const auto &p : pts)
        if (dist(c.c, p) > c.r + 1e-9)
            return false;
    return true;
}

Circle welzl(vector<Point> &P, vector<Point> R, int n) {
    if (n == 0 || R.size() == 3) {
        if (R.empty()) return {{0, 0}, 0};
        if (R.size() == 1) return {R[0], 0};
        if (R.size() == 2) return circleFrom2Points(R[0], R[1]);
        return circleFrom3Points(R[0], R[1], R[2]);
    }

    Point p = P[n - 1];
    Circle d = welzl(P, R, n - 1);

    if (dist(d.c, p) <= d.r + 1e-9)
        return d;
    R.push_back(p);
    return welzl(P, R, n - 1);
}

Circle minimumEnclosingCircle(vector<Point> points) {
    return welzl(points, {}, (int)points.size());
}
