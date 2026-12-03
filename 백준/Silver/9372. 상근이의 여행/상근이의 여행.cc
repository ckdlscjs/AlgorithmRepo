/*
1.접근방식:

2.시간복잡도:

*/
#include <bits/stdc++.h>
int T, N, M, a, b;
std::vector<int> parents;
int Find(int node)
{
    if(parents[node] == -1 || parents[node] == node) return parents[node] = node;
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
    std::cin >> T;
    while(T-- > 0)
    {
        std::cin >> N >> M;
        parents.clear();
        parents.resize(N+1, -1);
        std::vector<std::tuple<int, int>> edges;
        for(int i = 0; i < M; i++)
        {
            std::cin >> a >> b;
            edges.push_back({a, b});
        }
        int cnt = 0;
        for(const auto& iter : edges)
        {
            auto [a, b] = iter;
            if(Find(a) == Find(b)) continue;
            cnt++;
            Union(a, b);
        }
        std::cout << cnt << '\n';
    }
    return 0;
}

