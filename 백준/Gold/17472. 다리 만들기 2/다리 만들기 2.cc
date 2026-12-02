/*
1.접근방식:

2.시간복잡도:

*/
#include <bits/stdc++.h>
#define ti5 std::tuple<int, int, int, int, int> //dist, dir, area, y, x
#define INF 100
int N, M, arr[11][11], cost[7][7];
const int dy[] = {0, 0, 1, -1};
const int dx[] = {1, -1, 0, 0};
std::vector<int> parents;
int Find(int node)
{
    if(parents[node] == node) return node;
    if(parents[node] == -1) return parents[node] = node;
    return parents[node] = Find(parents[node]);
}
void Union(int node1, int node2)
{
    int root1 = Find(node1);
    int root2 = Find(node2);
    if(root1 == root2) return;
    if(root1 > root2) parents[root2] = root1;
    else parents[root1] = root2;
}
int main()
{
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);
    std::cin >> N >> M;
    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < M; j++)
        {
            std::cin >> arr[i][j];
            arr[i][j] = arr[i][j] == 1 ? -1 : 0; 
        }
    }
        
    //Numbering
    int num = 1;
    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < M; j++)
        {
            if(arr[i][j] == -1)
            {
                std::queue<std::pair<int, int>> q;
                q.push({i, j});
                arr[i][j] = num;
                while(q.size())
                {
                    auto [cy, cx] = q.front();
                    q.pop();
                    for(int dir = 0; dir < 4; dir++)
                    {
                        int ny = cy + dy[dir];
                        int nx = cx + dx[dir];
                        if(ny < 0 || nx < 0 || ny >= N || nx >= M) continue;
                        if(arr[ny][nx] == -1)
                        {
                            arr[ny][nx] = num;
                            q.push({ny, nx});
                        }
                    }
                }
                num++;
            }
        }
    }
    /*
    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < M; j++)
        {
            std::cout << arr[i][j] << ' ';
        }
        std::cout << '\n';
    }
    std::cout << '\n';
    */
    parents.resize(num, -1);
    std::queue<ti5> q;
    //CheckWay
    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < M; j++)
        {
            if(arr[i][j] == 0) continue;
            for(int dir = 0; dir < 4; dir++)
                q.push({0, dir, arr[i][j], i, j});
        }
    }
    std::fill_n(&cost[0][0], 7*7, INF);
    while(q.size())
    {
        auto [dist, dir, area, cy, cx] = q.front();
        q.pop();
        int ny = cy + dy[dir];
        int nx = cx + dx[dir];
        if(ny < 0 || nx < 0 || ny >= N || nx >= M) continue;
        if(arr[ny][nx] == area) continue;
        if(arr[ny][nx] == 0) q.push({dist+1, dir, area, ny, nx});
        if(dist >= 2)
            cost[area][arr[ny][nx]] = std::min(cost[area][arr[ny][nx]], dist);
    }
    std::vector<std::tuple<int, int, int>> edges; //w, u, v
    for(int i = 1; i < num; i++)
        for(int j = 1; j < num; j++)
            if(cost[i][j] < INF)
            {
                edges.push_back({cost[i][j], i, j});
                //std::cout << cost[i][j] << ' ' << i << ' ' << j << '\n';
            }
    //std::cout << '\n';
                
    std::sort(edges.begin(), edges.end());
    int ans = 0;
    for(const auto& iter : edges)
    {
        auto [w, u, v] = iter;
        if(Find(u) == Find(v)) continue;
        Union(u, v);
        //std::cout << w << u << v << '\n';
        ans += w;
    }
    //std::cout << parents[1] << ' ';
    for(int i = 2; i < num; i++)
        if(Find(1) != Find(i))
        {
            std::cout << -1;
            return 0;
        }
    std::cout << ans;
           
    //std::cout << ans;
    return 0;
}

