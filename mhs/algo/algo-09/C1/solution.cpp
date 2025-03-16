#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Segment {
    int l, r;
};

int main() {
    int n;
    cin >> n;

    vector<Segment> segs(n);
    for (int i = 0; i < n; i++) {
        cin >> segs[i].l >> segs[i].r;
    }

    sort(segs.begin(), segs.end(),
         [](const Segment &a, const Segment &b) { return a.r < b.r; });

    vector<int> points;
    int last_point = -1;
    for (int i = 0; i < n; i++) {
        if (points.empty() || segs[i].l > last_point) {
            last_point = segs[i].r;
            points.push_back(last_point);
        }
    }

    cout << points.size() << endl;
    for (int i = 0; i < points.size(); i++) {
        cout << points[i];
        if (i < points.size() - 1)
            cout << " ";
    }
    cout << endl;

    return 0;
}