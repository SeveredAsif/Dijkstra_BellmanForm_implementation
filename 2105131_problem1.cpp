#include <bits/stdc++.h>
using namespace std;

struct Point
{
    int city, oil;
};

struct Edge
{
    int src, dest, weight;
};

vector<int> dijkstra(int V, vector<vector<int>> adj[], int S)
{
    // cout<<"here"<<endl;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> dist(V, 1e9);
    pq.push({S, 0});
    dist[S] = 0;
    while (!pq.empty())
    {

        int node = pq.top().first;
        int nodedist = pq.top().second;
        pq.pop();

        for (auto it : adj[node])
        {
            int node = it[0];
            int nodeWeight = it[1];

            if (dist[node] >= nodedist + nodeWeight)
            {
                dist[node] = nodedist + nodeWeight;
                pq.push({node, dist[node]});
            }
        }
    }

    return dist;
}

int main()
{
    int N, M, C;
    cin >> N >> M >> C;
    int cost[N];
    for (int i = 0; i < N; i++)
    {
        cin >> cost[i];
    }
    vector<Point> cities;
    vector<Edge> graph;
    int cap = 0;
    int index = 0;
    unordered_map<int, int> myMap;
    for (int i = 1; i <= N;)
    {
        // cout << i << "," << cap << endl;
        if (cap == 0)
        {
            myMap[i] = index;
            // cout << index << endl;
        }
        cities.push_back({i, cap});
        cap++;
        index++;
        if (cap > C)
        {
            cap = 0;
            i++;
        }
    }
    int costIndex = 0;
    for (int i = 0; i < cities.size(); i++)
    {
        if (cities[i].city == cities[i + 1].city)
        {
            graph.push_back({i, i + 1, cost[costIndex]});
        }
        else
        {
            costIndex++;
        }
    }
    for (int i = 0; i <= cities.size(); i++)
    {
        // cout << cities[i].city << endl;
    }
    for (int i = 1; i <= N; i++)
    {
        // cout << myMap[i] << endl;
    }

    for (int i = 0; i < M; i++)
    {
        int a, b, w;
        cin >> a >> b >> w;
        int from = myMap[a] + C;
        // cout << cities[myMap[a]].city << " " << cities[from].city << endl;
        int to = myMap[b] + C - w;
        while (cities[to].city == b)
        {
            // cout << "here" << endl;
            graph.push_back({from, to, 0});
            from--;
            to--;
        }
        from = myMap[b] + C;
        to = myMap[a] + C - w;
        while (cities[to].city == a)
        {
            graph.push_back({from, to, 0});
            from--;
            to--;
        }

        // adj[a].push_back({b, w});
    }
    vector<vector<int>> adj[N * (C + 1)];
    for (auto it : graph)
    {
        vector<int> t1;
        // cout<<it.src<<" "<<it.dest<<" "<<it.weight<<endl;
        t1.push_back(it.dest);
        t1.push_back(it.weight);
        adj[it.src].push_back(t1);
    }
    // cout<<"didnt crash"<<endl;
    int source, destination;
    cin >> source >> destination;
    // vector<int> ans(N + 1);
    vector<int> ans = dijkstra(N * (C + 1), adj, myMap[source]);
    // for(int i=myMap[destination];i<=myMap[destination]+C;i++){
    //     cout << ans[i] <<endl;
    // }
    if (ans[myMap[destination]] == 1e9)
    {
        cout << "impossible" << endl;
    }
    else
    {
        cout << ans[myMap[destination]] << endl;
    }
}