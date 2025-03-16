#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

struct Point {
    long long x, y;

    Point(long long x = 0, long long y = 0) : x(x), y(y) {}

    bool operator<(const Point &other) const {
        if (x != other.x)
            return x < other.x;
        return y < other.y;
    }

    bool operator==(const Point &other) const {
        return x == other.x && y == other.y;
    }
};

long long dist2(const Point &a, const Point &b) {
    long long dx = a.x - b.x;
    long long dy = a.y - b.y;
    return dx * dx + dy * dy;
}

double getParameter(const Point &a, const Point &b, const Point &p) {
    if (a.x == b.x && a.y == b.y) {
        return 0.0;
    }

    long long dx = b.x - a.x;
    long long dy = b.y - a.y;

    long long px = p.x - a.x;
    long long py = p.y - a.y;

    double numerator = (double)(px * dx + py * dy);
    double denominator = (double)(dx * dx + dy * dy);

    return numerator / denominator;
}

int main() {
    int n;
    cin >> n;

    vector<Point> points(n);
    for (int i = 0; i < n; i++) {
        cin >> points[i].x >> points[i].y;
    }

    int q;
    cin >> q;

    if (n == 1) {
        Point unique_point = points[0];
        for (int i = 0; i < q; i++) {
            Point query;
            cin >> query.x >> query.y;
            cout << unique_point.x << " " << unique_point.y << endl;
        }
        return 0;
    }

    Point a = points[0];
    Point b = points[0];
    for (int i = 1; i < n; i++) {
        if (!(points[i] == a)) {
            b = points[i];
            break;
        }
    }

    if (a == b) {
        for (int i = 0; i < q; i++) {
            Point query;
            cin >> query.x >> query.y;
            cout << a.x << " " << a.y << endl;
        }
        return 0;
    }

    vector<pair<double, Point>> params;
    for (int i = 0; i < n; i++) {
        double t = getParameter(a, b, points[i]);
        params.push_back({t, points[i]});
    }

    sort(params.begin(), params.end());

    for (int i = 0; i < q; i++) {
        Point query;
        cin >> query.x >> query.y;

        double query_t = getParameter(a, b, query);

        auto it = lower_bound(params.begin(), params.end(),
                              make_pair(query_t, Point()));

        Point closest;
        long long min_dist = -1;

        if (it != params.end()) {
            long long d = dist2(it->second, query);
            if (min_dist == -1 || d < min_dist ||
                (d == min_dist && it->second < closest)) {
                min_dist = d;
                closest = it->second;
            }
        }

        if (it != params.begin()) {
            auto prev_it = prev(it);
            long long d = dist2(prev_it->second, query);
            if (min_dist == -1 || d < min_dist ||
                (d == min_dist && prev_it->second < closest)) {
                min_dist = d;
                closest = prev_it->second;
            }
        }

        cout << closest.x << " " << closest.y << endl;
    }

    return 0;
}