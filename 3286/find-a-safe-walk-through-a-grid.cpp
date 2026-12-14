class Solution {
  public:
    bool findSafeWalk(vector<vector<int>>& grid, int health) {
      int m = grid.size(), n = grid[0].size();
      vector<vector<int>> hp(m, vector<int>(n, 0));
      vector<int> dr = {-1, 0, 1, 0};
      vector<int> dc = {0, 1, 0, -1};
      queue<tuple<int, int, int>> q;
      int h = health - grid[0][0];
      hp[0][0] = h;
      q.push({0, 0, h});
      while (!q.empty()) {
        auto [r, c, h] = q.front(); q.pop();
        if (hp[r][c] > h) {
          continue;
        }
        for (int i = 0; i < 4; i++) {
          int nr = r + dr[i];
          int nc = c + dc[i];
          if (nr < 0 or nr == m or nc < 0 or nc == n) {
            continue;
          }
          int nh = h - grid[nr][nc];
          if (nh > 0 and hp[nr][nc] < nh) {
            hp[nr][nc] = nh;
            q.push({nr, nc, nh});
          }
        }
      }
      return hp[m - 1][n - 1] > 0;
    }
};
