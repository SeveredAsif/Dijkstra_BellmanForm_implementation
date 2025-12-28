// 11:08 pm - 11:39 
#include <bits/stdc++.h>
using namespace std;

vector<int> dijkstra(int V, vector<vector<int>> adj[], int S, vector<int> &par, unordered_map<int, int> myMap)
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

            if (dist[nodee] >= nodedist + nodeWeight + myMap[nodee])
            {
                dist[nodee] = nodedist + nodeWeight + myMap[nodee];
                pq.push({dist[nodee], nodee});
                par[nodee] = node;
            }
        }
    }

    return dist;
}

int main()
{
    int n, f;
    cin >> n >> f;
    unordered_map<int, int> myMap;
    unordered_map<string, int> mine;
    unordered_map<int, string> an;
    for (int i = 0; i < n; i++)
    {
        string a;
        int l;
        cin >> a >> l;
        myMap[i] = l;
        mine[a] = i;
        an[i] = a;
    }
    vector<vector<int>> adj[n];
    for (int i = 0; i < f; i++)
    {
        string a1, a2;
        int t;
        cin >> a1 >> a2 >> t;
        vector<int> t1;
        vector<int> t2;
        t1.push_back(mine[a2]);
        t2.push_back(mine[a1]);
        t1.push_back(t);
        t2.push_back(t);
        adj[mine[a1]].push_back(t1);
        adj[mine[a2]].push_back(t2);
    }

    string s, d;
    cin >> s >> d;
    vector<int> par(n, -1);
    vector<int> ans = dijkstra(n, adj, mine[s], par, myMap);
    cout<<ans[mine[d]]<<endl;
    stack<string> st;
    string current = d;
    while (current != s)
    {
        st.push(current);
        current = an[par[mine[current]]];
    }
    st.push(s);
    while (st.top() != d)
    {
        cout << st.top() << "->";
        st.pop();
    }
    cout << st.top() << endl;
    st.pop();
}