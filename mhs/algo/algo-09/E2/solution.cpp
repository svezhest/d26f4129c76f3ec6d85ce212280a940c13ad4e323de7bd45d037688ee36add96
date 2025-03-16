#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Event {
    int pos, type;
    Event(int p, int t) : pos(p), type(t) {}
    bool operator<(const Event &e) const { return pos < e.pos; }
};

int main() {
    int n, m;
    cin >> n >> m;

    vector<Event> events;

    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        if (a > b)
            swap(a, b);
        events.push_back(Event(a, 1));
        events.push_back(Event(b + 1, -1));
    }

    sort(events.begin(), events.end());

    vector<int> points(m);
    vector<int> indices(m);
    for (int i = 0; i < m; i++) {
        cin >> points[i];
        indices[i] = i;
    }

    sort(indices.begin(), indices.end(),
         [&](int i, int j) { return points[i] < points[j]; });

    vector<int> result(m);
    int event_idx = 0;
    int active = 0;

    for (int i = 0; i < m; i++) {
        int idx = indices[i];
        int x = points[idx];

        while (event_idx < events.size() && events[event_idx].pos <= x) {
            active += events[event_idx].type;
            event_idx++;
        }

        result[idx] = active;
    }

    for (int i = 0; i < m; i++) {
        cout << result[i];
        if (i < m - 1)
            cout << " ";
    }
    cout << endl;

    return 0;
}
