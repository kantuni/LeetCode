class Solution {
  public:
    bool findSafeWalk(vector<vector<int>>& grid, int health) {
      int m = grid.size(), n = grid[0].size();
      vector<vector<int>> hp(m, vector<int>(n, 0));
      vector<int> dr = {-1, 0, 1, 0};
      vector<int> dc = {0, 1, 0, -1};
      deque<tuple<int, int, int>> dq;
      int h = health - grid[0][0];
      hp[0][0] = h;
      dq.push_front({0, 0, h});
      while (!dq.empty()) {
        auto [r, c, h] = dq.front(); dq.pop_front();
        if (r == m - 1 and c == n - 1 and h > 0) {
          return true;
        }
        for (int i = 0; i < 4; i++) {
          int nr = r + dr[i];
          int nc = c + dc[i];
          if (nr < 0 or nr == m or nc < 0 or nc == n) {
            continue;
          }
          int nh = h - grid[nr][nc];
          if (nh <= hp[nr][nc]) {
            continue;
          }
          if (nh == h) {
            dq.push_front({nr, nc, nh});
          } else {
            dq.push_back({nr, nc, nh});
          }
          hp[nr][nc] = nh;
        }
      }
      return hp[m - 1][n - 1] > 0;
    }
};
