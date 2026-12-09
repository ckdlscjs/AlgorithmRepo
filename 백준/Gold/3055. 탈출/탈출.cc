// C++ 예제 코드
#include <bits/stdc++.h>
#define ti2 std::tuple<int, int>
const int dy[] = {0, 0, 1, -1};
const int dx[] = {1, -1, 0, 0};
int R, C, cost[52][52];
ti2 _D;
std::vector<std::string> arr;
std::queue<ti2> sq, wq;
int main() 
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cin >> R >> C;
    arr.resize(R);
    for(int i = 0; i < R; i++)
    {
        std::cin >> arr[i];
        for(int j = 0; j < C; j++)
        {
            if(arr[i][j] == 'S') {sq.push({i, j}); cost[i][j] = 1;}
            if(arr[i][j] == 'D') _D = std::make_pair(i, j);
            if(arr[i][j] == '*') wq.push({i, j});
        }
    }
    while(sq.size())
    {
        int sqsize = sq.size();
        while(sqsize--)
        {
            auto [y, x] = sq.front(); sq.pop();
            if(arr[y][x] == '*') continue;
            for(int dir = 0; dir < 4; dir++)
            {
                int ny = y + dy[dir];
                int nx = x + dx[dir];
                if(ny < 0 || nx < 0 || ny >= R || nx >= C) continue;
                if(arr[ny][nx] == 'X' || arr[ny][nx] == '*' || cost[ny][nx]) continue;
                cost[ny][nx] = cost[y][x] + 1;
                sq.push({ny, nx});
            }
        }

        int wqsize = wq.size();
        while(wqsize--)
        {
            auto [y, x] = wq.front(); wq.pop();
            for(int dir = 0; dir < 4; dir++)
            {
                int ny = y + dy[dir];
                int nx = x + dx[dir];
                if(ny < 0 || nx < 0 || ny >= R || nx >= C) continue;
                if(arr[ny][nx] == 'X' || arr[ny][nx] == '*' || arr[ny][nx] == 'D') continue;
                wq.push({ny, nx});
                arr[ny][nx] = '*';
            }
        }
    }
    if(cost[std::get<0>(_D)][std::get<1>(_D)]) std::cout << cost[std::get<0>(_D)][std::get<1>(_D)]-1;
    else std::cout << "KAKTUS";
    return 0;
}