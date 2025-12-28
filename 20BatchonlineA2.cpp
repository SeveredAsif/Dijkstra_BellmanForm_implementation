// 8:51 pm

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
    int s1, r1, s2, r2;
    cin >> s1 >> r1 >> s2 >> r2;
    unordered_map<string, int> myMap;
    unordered_map<int, string> mine;
    unordered_map<string, int> myMap2;
    unordered_map<int, string> mine2;
    vector<vector<int>> adj1[s1];
    int count = 0;
    for (int i = 0; i < r1; i++)
    {
        string a1, a2;
        int c;
        cin >> a1 >> a2 >> c;
        if (myMap.find(a1) == myMap.end())
        {
            mine[count] = a1;
            myMap[a1] = count++;
        }
        if (myMap.find(a2) == myMap.end())
        {
            mine[count] = a2;
            myMap[a2] = count++;
        }
        vector<int> t;
        t.push_back(myMap[a2]);
        t.push_back(c);
        vector<int> t2;
        t2.push_back(myMap[a1]);
        t2.push_back(c);
        adj1[myMap[a1]].push_back(t);
        adj1[myMap[a2]].push_back(t2);
    }

    vector<vector<int>> adj2[s2];
    count = 0;

    for (int i = 0; i < r2; i++)
    {
        string a1, a2;
        int c;
        cin >> a1 >> a2 >> c;
        if (myMap2.find(a1) == myMap2.end())
        {
            mine2[count] = a1;
            myMap2[a1] = count++;
        }
        if (myMap2.find(a2) == myMap2.end())
        {
            mine2[count] = a2;
            myMap2[a2] = count++;
        }
        vector<int> t;
        t.push_back(myMap2[a2]);
        t.push_back(c);
        vector<int> t2;
        t2.push_back(myMap2[a1]);
        t2.push_back(c);
        adj2[myMap2[a1]].push_back(t);
        adj2[myMap2[a2]].push_back(t2);
    }

    int p1;
    cin >> p1;
    vector<pair<int, int>> port1;
    for (int i = 0; i < p1; i++)
    {
        string city;
        int cost;
        cin >> city >> cost;
        port1.push_back({myMap[city], cost});
    }
    int p2;
    cin >> p2;
    vector<pair<int, int>> port2;
    for (int i = 0; i < p2; i++)
    {
        string city;
        int cost;
        cin >> city >> cost;
        port2.push_back({myMap2[city], cost});
    }
    string s, d;
    cin >> s >> d;
    vector<int> par1(s1, -1);
    vector<int> par2(s2, -1);
    vector<int> ans1 = dijkstra(s1, adj1, myMap[s], par1);
    vector<int> ans2 = dijkstra(s2, adj2, myMap2[d], par2);

    int smallestCost1 = 1e9;
    int smallestCost2 = 1e9;
    int smallestIndex1 = 0;
    int smallestIndex2 = 0;

    for (int i = 0; i < port1.size(); i++)
    {
        if (ans1[port1[i].first] + port1[i].second < smallestCost1)
        {
            smallestCost1 = ans1[port1[i].first] + port1[i].second;
            smallestIndex1 = port1[i].first;
        }
    }

    for (int i = 0; i < port2.size(); i++)
    {
        if (ans2[port2[i].first] + port2[i].second < smallestCost2)
        {
            smallestCost2 = ans2[port2[i].first] + port2[i].second;
            smallestIndex2 = port2[i].first;
        }
    }
    cout << smallestCost2 + smallestCost1 << endl;

    stack<string> path;
    string current = mine[smallestIndex1];
    while (current != s)
    {
        path.push(current);
        current = mine[par1[myMap[current]]];
    }
    path.push(s);
    while (!path.empty())
    {
        cout << path.top() << "->";
        path.pop();
    }
    current = mine2[smallestIndex2];
    while (current != d)
    {
        cout << current << "->";
        current = mine2[par2[myMap2[current]]];
    }
    cout << d << endl;
}