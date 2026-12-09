#include "Graph.h"
using namespace std;

int main()
{
    Graph g1;
    for (int i = 0; i < 6; i++)        // vertices 0..5
        g1.addVertex();

    g1.addEdge(0, 1);
    g1.addEdge(1, 2);
    g1.addEdge(1, 3);
    g1.addEdge(1, 4);
    g1.addEdge(4, 5);
    g1.addEdge(2, 5);
    g1.addEdge(3, 5);

    g1.showGraphComponents();

    cout << "\n\n Traverse Graph Applying DFS \n";
    g1.dfs(0);

    cout << "\n\n Traverse Graph Applying BFS \n";
    int found = g1.bfs(0);

    cout << "\n\n BFS discovered " << found << " of " << g1.size() << " vertices: "
        << (found == g1.size() ? "the graph is connected" : "the graph is NOT connected") << endl;

    cout << "\n BFS tree, parent of each vertex:\n";
    for (int v = 0; v < g1.size(); v++)
        cout << "   parent(" << v << ") = " << g1.parentOf(v) << endl;

    cout << "\n Is 2-5 an edge? " << boolalpha << g1.hasEdge(2, 5)
        << "   Is 0-5 an edge? " << g1.hasEdge(0, 5) << endl;

    try {
        g1.addEdge(2, 9);              // vertex 9 does not exist
    }
    catch (const out_of_range& e) {
        cout << "\n Error caught: " << e.what() << endl;
    }
    return 0;
}
