#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    vector<int> bellman_ford(int V, vector<vector<int>> &edges, int S)
    {
        vector<int> dist(V, 1e8);
        dist[S - 1] = 0;
        for (int i = 0; i < V - 1; i++)
        {
            for (auto it : edges)
            {
                int from = it[0] - 1;
                int destination = it[1] - 1;
                int weight = it[2];
                if (dist[from] != 1e8 && dist[from] + weight < dist[destination])
                {
                    dist[destination] = dist[from] + weight;
                }
            }
        }
        for (auto it : edges)
        {
            int from = it[0] - 1;
            int destination = it[1] - 1;
            int weight = it[2];
            if (dist[from] != 1e8 && dist[from] + weight < dist[destination])
            {
                return {-1};
            }
        }

        return dist;
    }
};

int main()
{
    int N, M;
    cin >> N >> M;
    vector<vector<int>> edges;

    for (int i = 0; i < M; ++i)
    {
        vector<int> temp;
        for (int j = 0; j < 3; ++j)
        {
            int x;
            cin >> x;
            temp.push_back(x);
        }
        edges.push_back(temp);
        temp.clear();
    }

    int A, B, L, H, S, D;
    cin >> A >> B >> L >> H >> S >> D;

    Solution solution;
    vector<int> prevResult;
    prevResult = solution.bellman_ford(N, edges, S);

    int flag = 0;

    vector<int> res;
    Solution obj;
    for (int i = L; i <= H; i++)
    {
        edges.push_back({A, B, i});
        res = obj.bellman_ford(N, edges, S);
        if (res.size() != 1)
        {
            if (prevResult[D - 1] > res[D - 1])
            {
                cout << i << " " << res[D - 1] << endl;
                flag = 1;
                break;
            }
        }
        edges.pop_back();
        res.clear();
    }
    if (flag == 0)
    {
        cout << "impossible";
    }

    return 0;
}