class Solution {
  public:
    int shortestPath(vector<vector<int>>& grid, int k) {
      const int INF = 1e9;
      int m = grid.size(), n = grid[0].size();
      if (k + 1 >= m + n - 2) {
        return m + n - 2;
      }
      vector<int> dr = {-1, 0, 1, 0};
      vector<int> dc = {0, 1, 0, -1};
      queue<tuple<int, int, int, int>> q;
      vector<vector<map<int, int>>> memo(m, vector(n, map<int, int>()));
      q.push({0, 0, 0, k});
      int ans = INF;
      while (!q.empty()) {
        auto [r, c, d, h] = q.front(); q.pop();
        if (r == m - 1 and c == n - 1) {
          ans = min(ans, d);
        }
        for (int i = 0; i < 4; i++) {
          int nr = r + dr[i];
          int nc = c + dc[i];
          if (nr < 0 or nr == m or nc < 0 or nc == n) {
            continue;
          }
          if (grid[nr][nc] == 1 and h > 0) {
            if (memo[nr][nc].count(h - 1) == 0 or memo[nr][nc][h - 1] >= d + 1) {
              memo[nr][nc][h] = d + 1;
              q.push({nr, nc, d + 1, h - 1});
            }
          } else if (grid[nr][nc] == 0) {
            if (memo[nr][nc].count(h) == 0 or memo[nr][nc][h] >= d + 1) {
              memo[nr][nc][h] = d + 1;
              q.push({nr, nc, d + 1, h});
            }
          }
        }
      }
      return ans != INF ? ans : -1;
    }
};
