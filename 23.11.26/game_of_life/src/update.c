void update(int n, int** next, int** data){
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int cnt = 0;
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    if (di == 0 && dj == 0) continue;
                    int ni = (i + di + n) % n;
                    int nj = (j + dj + n) % n;
                    cnt += data[ni][nj];
                }
            }
            if (data[i][j]) next[i][j] = (cnt == 2 || cnt == 3);
            else            next[i][j] = (cnt == 3);
        }
    }
};