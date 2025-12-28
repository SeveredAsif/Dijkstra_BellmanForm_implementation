// start : 6:45 pm

#include <bits/stdc++.h>
using namespace std;

vector<int> dijkstra(int V, vector<vector<int>> adj[], int S, vector<int> &par)
{
    // cout<<"here"<<endl;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> dist(V, 1e9);
    pq.push({0, S});
    dist[S] = 0;
    while (!pq.empty())
    {

        int node = pq.top().second;
        int nodedist = pq.top().first;
        pq.pop();

        for (auto it : adj[node])
        {
            int nodee = it[0];
            int nodeWeight = it[1];

            if (dist[nodee] >= nodedist + nodeWeight)
            {
                dist[nodee] = nodedist + nodeWeight;
                pq.push({dist[nodee], nodee});
                par[nodee] = node;
            }
        }
    }

    return dist;
}

int main()
{
    int s, r;
    cin >> s >> r;
    vector<vector<int>> adj[s+1];
    for (int i = 0; i < r; i++)
    {
        vector<int> t1;
        int u, v, t;
        cin >> u >> v >> t;
        t1.push_back(v);
        t1.push_back(t);
        adj[u].push_back(t1);
    }
    int f;
    cin >> f;
    vector<int> par1(s+1, -1);
    vector<int> dist = dijkstra(s, adj, f, par1);
    vector<int> dist2(s+1, 0);
    vector<int> par2(s+1, -1);
    for (int i = 0; i < s; i++)
    {
        vector<int> dist3 = dijkstra(s, adj, i, par2);
        dist2[i] = dist[i] + dist3[f];
        cout << dist2[i] <<endl;
    }

    int smallest = 1e9;
    int smallestIndex = 0;
    for (int i = 0; i < s; i++)
    {
        if (dist2[i] < smallest && i!=f)
        {
            smallest = dist2[i];
            smallestIndex = i;
        }
    }

    vector<int> par3(s+1, -1);
    dijkstra(s, adj, smallestIndex, par3);
    cout << "Minimum Total time: " << smallest << endl;
    cout << endl;
    cout << "Paths:" << endl;
    int current = smallestIndex;
    stack<int> path;
    while (current != f)
    {
        cout<<current << endl;
        path.push(current);
        current = par1[current];
    }
    path.push(f);

    while (!path.empty())
    {
        if (path.top() != smallestIndex)
        {
            cout << path.top() << "->";
            path.pop();
        }
        else
        {
            cout << path.top();
            path.pop();
        }
    }
    cout << "(time: " << dist[smallestIndex] << ")" << endl;
    current = f;
    while (current != smallestIndex)
    {
        cout<<current<<endl;
        path.push(current);
        current = par3[current];
    }
    path.push(smallestIndex);

    while (!path.empty())
    {
        if (path.top() != f)
        {
            cout << path.top() << "->";
            path.pop();
        }
        else
        {
            cout << path.top();
            path.pop();
        }
    }
    cout << "(time: " << dist2[smallestIndex] - dist[smallestIndex] << ")" << endl;
}

//8:50 pm