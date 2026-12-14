#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Graph {
    public: 
        Graph(int n) : adj(n) {}

        void addEdge(int u, int v) {
            // Undirected: Add the edge in both directions
            adj[u].push_back(v);
            adj[v].push_back(u);

            return;
        }

        void dfs(int start) { // Go deep as possible down one path, then up
            vector<bool> visited(adj.size(), false);
            dfsHelper(start, visited);
            
            cout << endl;
        }

        void bfs(int start) { // Go to all the neighbors first, then their neighbors (layer by layer)
            vector<bool> visited(adj.size(), false);
            queue<int> q; q.push(start); visited[start] = true; // Mark as visited and push to queue
            
            while (!q.empty()) {
                int u = q.front();
                q.pop();

                cout << u << " ";
                for (int v : adj[u]) {
                    // If v is not visited, push it
                    if (visited[v] == false) {
                        visited[v] = true;
                        q.push(v);
                    }
                }
            }

            cout << "\n";
        }
    private:
        vector<vector<int>> adj; // adj[u] = list of u's neighbors

        void dfsHelper(int u, vector<bool>& visited) {
            if (visited[u]) return;

            // Mark as visited
            visited[u] = true;
            cout << u << " ";

            // For each neighbor v: if not visited, recurse on v
            for (int v : adj[u]) {
                if (visited[v] == false) {
                    dfsHelper(v, visited);
                }
            }
        }
};

int main() {
    Graph g(5);

    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(3, 1);
    g.addEdge(2, 3);

    g.dfs(0);
    g.bfs(0);

    return 0;
}