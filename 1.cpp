#include <iostream>
#include <vector>
#include <queue>
#include <cstdlib>
#include <omp.h>
using namespace std;

void bfs(int start, int n, vector<vector<int>> adj)
{
    vector<int> vis(n, 0);
    queue<int> q;
    q.push(start);
    vis[start] = 1;

    while (!q.empty())
    {
        int front = q.front();
        q.pop();

        for (int neighbour : adj[start])
        {
            if (!vis[neighbour])
            {
                q.push(neighbour);
                vis[neighbour] = 1;
            }
        }
    }
}
void bfsP(int start, int n, vector<vector<int>> &adj)
{
    vector<int> vis(n, 0);
    queue<int> q;
    q.push(start);
    vis[start] = 1;

    while (!q.empty())
    {
        int front = q.front();
        q.pop();
#pragma omp parallel for
        for (int neighbour : adj[start])
        {
#pragma omp critical
            if (!vis[neighbour])
            {
                q.push(neighbour);
                vis[neighbour] = 1;
            }
        }
    }
}

void dfs(int start, int n, vector<vector<int>> &adj, vector<int> &vis)
{
    vis[start] = 1;
    for (int neighbour : adj[start])
    {
        if (!vis[neighbour])
        {
            dfs(neighbour, n, adj, vis);
        }
    }
}

void dfsP(int start, int n, vector<vector<int>> &adj, vector<int> &vis)
{
    vis[start] = 1;

#pragma omp parallel for
    for (int neighbour : adj[start])
    {
        if (!vis[neighbour])
        {
            dfsP(neighbour, n, adj, vis);
        }
    }
}
int main()

{

    int n = 200000;
    int edges = 500000;
    vector<vector<int>> adj(n);

    for (int i = 0; i < n; i++)
    {
        int u = rand() % n;
        int v = rand() % n;

        if (u != v)
        {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }

    double start, end;

    cout << "--------------Seq BFS------------------" << endl;
    start = omp_get_wtime();
    bfs(0, n, adj);
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "--------------Parallel BFS------------------" << endl;
    start = omp_get_wtime();
    bfsP(0, n, adj);
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "--------------Seq DFS------------------" << endl;
    start = omp_get_wtime();
    vector<int> vis1(n, 0);
    dfs(0, n, adj, vis1);
    end = omp_get_wtime();
    cout << end - start << endl;

    cout << "--------------Parallel DFS------------------" << endl;
    start = omp_get_wtime();
    vector<int> vis2(n, 0);
    dfsP(0, n, adj, vis2);
    end = omp_get_wtime();
    cout << end - start << endl;
    return 0;
}