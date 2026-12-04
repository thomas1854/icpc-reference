// Finds all bridge edges (cut-edges) in a graph using Tarjan's depth-first search algorithm.
// A bridge is an edge whose removal splits a connected piece of the graph into two separate parts.
// Assumes 0-indexed vertices [0, num_vertices - 1] and an undirected graph represented by an
// adjacency list where every undirected edge {u, v} appears in both adj[u] and adj[v].
struct TarjanBridges
{
    int num_vertices;
    int timer;
    vector<vector<int>> adj;
    vector<int> discovery_time;
    vector<int> lowest_reachable;
    vector<pair<int, int>> bridges;

    // Initializes the bridge finder for `n` vertices (0 to n - 1) using adjacency list `graph`.
    // What it does: Sets up arrays to track when each vertex is first visited (`discovery_time`)
    //   and the earliest vertex reachable from each subtree (`lowest_reachable`), and copies `graph`.
    // How to use: Construct the object with your vertex count and adjacency list before calling
    //   `add_edge` (optional) and `find_bridges()`. Example: `TarjanBridges tb(n, adj);`
    // What it returns: Nothing (constructor).
    TarjanBridges(int n, const vector<vector<int>> &graph)
        : num_vertices(n),
          timer(0),
          adj(graph),
          discovery_time(n, -1),
          lowest_reachable(n, n) {}

    // Adds a one-way directed entry `to` into `adj[from]`.
    // What it does: Appends `to` to the neighbor list of `from`. For an undirected edge between
    //   `u` and `v`, call `add_edge(u, v)` and `add_edge(v, u)` (unless both directions are already in `graph`).
    // How to use: Call `tb.add_edge(u, v);` after construction and before `tb.find_bridges();`.
    // What it returns: Nothing (`void`).
    void add_edge(int from, int to)
    {
        adj[from].push_back(to);
    }

    // Runs depth-first search starting at vertex `node` with parent `parent` in the DFS tree.
    // What it does: Assigns a visit timestamp to `node`, recursively explores unvisited neighbors,
    //   updates `lowest_reachable[node]` using child subtrees and back-edges (ignoring `parent`),
    //   and records `{node, parent}` as a bridge when `lowest_reachable[node] == discovery_time[node]`
    //   (meaning no path goes around the edge `(parent, node)` back up higher in the tree).
    // How to use: Usually called automatically by `find_bridges()`, or called directly as
    //   `tb.dfs(start_node)` for a single starting vertex.
    // What it returns: Nothing (`void`); discovered bridges are appended to `bridges`.
    void dfs(int node = 0, int parent = -1)
    {
        lowest_reachable[node] = discovery_time[node] = timer++;

        for (int next : adj[node])
        {
            if (discovery_time[next] == -1)
            {
                dfs(next, node);
                lowest_reachable[node] = min(lowest_reachable[node], lowest_reachable[next]);
            }
            else if (next != parent)
            {
                lowest_reachable[node] = min(lowest_reachable[node], discovery_time[next]);
            }
        }

        if (lowest_reachable[node] == discovery_time[node] && parent != -1)
        {
            bridges.push_back({node, parent});
        }
    }

    // Finds all bridges across the entire graph, including disconnected components.
    // What it does: Loops over every vertex from `0` to `num_vertices - 1` and starts `dfs(v)`
    //   whenever vertex `v` has not been visited yet (`discovery_time[v] == -1`).
    // How to use: Call `tb.find_bridges();` once after building the graph, then read `tb.bridges`
    //   (a `vector<pair<int, int>>` containing each bridge's endpoints).
    // What it returns: Nothing (`void`); results are stored in `bridges`.
    void find_bridges()
    {
        for (int v = 0; v < num_vertices; ++v)
        {
            if (discovery_time[v] == -1)
            {
                dfs(v);
            }
        }
    }
};