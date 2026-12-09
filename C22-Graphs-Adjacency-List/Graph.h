#pragma once
#include <list>
#include <queue>
#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <algorithm>
using namespace std;

class Graph
{
private:
    //------------------------------------------------------------------------------------
    // Adjacency list: vertices are numbered 0 to size()-1, and the number is the index.
    // neighbors[v] holds the vertices adjacent to v. Because the graph is undirected,
    // each edge (v, w) appears twice: w in neighbors[v], and v in neighbors[w].
    //------------------------------------------------------------------------------------
    vector< list<int> > neighbors;   // neighbors[v] = vertices adjacent to v
    vector<bool>        discovered;  // discovered[v] = true once a traversal reaches v
    vector<int>         parent;      // parent[v] = vertex that discovered v (-1 = none)

    void checkVertex(int v) const {
        if (v < 0 || v >= size())
            throw out_of_range("vertex " + to_string(v) + " does not exist");
    }

    void clearDiscovered() {
        discovered.assign(size(), false);
        parent.assign(size(), -1);
    }

    void dfsHelper(int v) {
        discovered[v] = true;
        for (int w : neighbors[v]) {
            if (!discovered[w]) {
                cout << " [" << v << "," << w << "]";   // tree edge
                parent[w] = v;
                dfsHelper(w);
            }
        }
    }

public:
    int size() const { return (int)(neighbors.size()); }

    // Adds a vertex and returns its number: 0, 1, 2, ...
    int addVertex() {
        neighbors.push_back(list<int>());
        discovered.push_back(false);
        parent.push_back(-1);
        return size() - 1;
    }

    // Undirected edge: v2 goes into v1's list and v1 into v2's list
    void addEdge(int v1, int v2) {
        checkVertex(v1);
        checkVertex(v2);
        if (v1 == v2) return;                       // no self-loops
        if (!hasEdge(v1, v2)) neighbors[v1].push_back(v2);
        if (!hasEdge(v2, v1)) neighbors[v2].push_back(v1);
    }

    bool hasEdge(int v, int w) const {
        const list<int>& adjacent = neighbors[v];  // reference: no copy
        return std::find(adjacent.begin(), adjacent.end(), w) != adjacent.end();
    }

    void showGraphComponents() const {
        for (int v = 0; v < size(); v++) {
            cout << " Vertex " << v << "\n\tNeighbors:";
            for (int w : neighbors[v]) cout << " " << w;
            cout << endl;
        }
    }

    // Prints the BFS tree edges; returns the number of vertices discovered
    int bfs(int v) {
        checkVertex(v);
        clearDiscovered();

        queue<int> q;
        discovered[v] = true;
        q.push(v);
        int count = 1;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int w : neighbors[u]) {
                if (!discovered[w]) {
                    cout << " [" << u << "," << w << "]";   // tree edge
                    discovered[w] = true;
                    parent[w] = u;
                    q.push(w);
                    count++;
                }
            }
        }
        return count;
    }

    // Prints the DFS tree edges
    void dfs(int v) {
        checkVertex(v);
        clearDiscovered();
        dfsHelper(v);
    }

    int parentOf(int v) const { checkVertex(v); return parent[v]; }
};
