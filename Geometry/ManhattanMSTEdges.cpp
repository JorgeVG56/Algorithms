#pragma GCC optimize("O3,unroll-loops")
#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const int INF = 1e9;

struct Point {
  ll x, y;
};

vector<array<ll, 3>> manhattanMSTEdges(vector<Point> points) {
  int n = points.size();
  vector<int> id(n); iota(begin(id), end(id), 0);

  vector<array<ll, 3>> edges;
  for(int k = 0; k < 4; k++) {
    sort(begin(id), end(id), [&](int i, int j) -> bool {
      return points[i].x + points[i].y < points[j].x + points[j].y;
    });

    map<int, int, greater<int>> active;
    for(auto i : id) {
      for(auto it = active.lower_bound(points[i].x); it != active.end(); active.erase(it++)) {
        int j = it -> second;
        if(points[i].x - points[i].y > points[j].x - points[j].y) break;
        edges.push_back({points[i].x - points[j].x + points[i].y - points[j].y, i, j});
      }
      active[points[i].x] = i;
    }

    for(auto & p : points) {
      if(k & 1) p.x *= -1;
      else swap(p.x, p.y);
    }
  }

  return edges;
}