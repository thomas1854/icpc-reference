// Black-box solver for Maximum Bipartite Matching using the Hopcroft-Karp algorithm.
// Models a bipartite graph with left vertices in [0, left_count - 1] and
// right vertices in [0, right_count - 1].
struct BipartiteMatchingSolver
{
    int left_count;
    
    // For each left vertex `u` in [0, left_count - 1], holds the list of right
    // vertices `v` in [0, right_count - 1] that have a directed edge from `u`.
    vector<vector<int>> adjacency_list;

    // For each left vertex `u` in [0, left_count - 1], holds the matched right
    // vertex `v`, or -1 if `u` is currently unmatched.
    vector<int> match_left;

    // For each right vertex `v` in [0, right_count - 1], holds the matched left
    // vertex `u`, or -1 if `v` is currently unmatched.
    vector<int> match_right;

    // Internal BFS layer depth for each left vertex `u` in [0, left_count - 1]:
    // 0 for unmatched left vertices at the start of a BFS phase, positive depth
    // for reachable matched left vertices along alternating paths, or -1 if
    // unvisited / exhausted in the current phase.
    vector<int> layer_depth;

    // Initializes the solver for a bipartite graph with `left_nodes` (0..left_nodes-1)
    // on the left side and `right_nodes` (0..right_nodes-1) on the right side.
    BipartiteMatchingSolver(int left_nodes, int right_nodes)
        : left_count(left_nodes),
          adjacency_list(left_nodes),
          match_left(left_nodes, -1),
          match_right(right_nodes, -1),
          layer_depth(left_nodes) {}

    // Adds a directed edge from left vertex `u` (0 <= u < left_count)
    // to right vertex `v` (0 <= v < right_count).
    void connect(int u, int v)
    {
        adjacency_list[u].push_back(v);
    }

    // Internal helper: partitions unmatched/matched left vertices into shortest
    // alternating layers to locate augmenting paths. Returns true if at least one
    // augmenting path exists.
    bool build_alternating_layers()
    {
        queue<int> q;
        for (int u = 0; u < left_count; ++u)
        {
            if (match_left[u] == -1)
            {
                layer_depth[u] = 0;
                q.push(u);
            }
            else
            {
                layer_depth[u] = -1;
            }
        }
        bool found = false;
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (int v : adjacency_list[u])
            {
                if (match_right[v] == -1)
                {
                    found = true;
                }
                if (match_right[v] != -1 && layer_depth[match_right[v]] == -1)
                {
                    layer_depth[match_right[v]] = layer_depth[u] + 1;
                    q.push(match_right[v]);
                }
            }
        }
        return found;
    }

    // Internal helper: finds and augments a vertex-disjoint augmenting path
    // starting from left vertex `u` along valid layer transitions.
    // Returns true if a matching edge was augmented.
    bool augment_from_left(int u)
    {
        for (int v : adjacency_list[u])
        {
            if (match_right[v] == -1 || (layer_depth[match_right[v]] == layer_depth[u] + 1 && augment_from_left(match_right[v])))
            {
                match_left[u] = v;
                match_right[v] = u;
                return true;
            }
        }
        layer_depth[u] = -1;
        return false;
    }

    // Computes and returns the maximum cardinality matching size after all
    // edges have been added via `connect`. After calling this, `match_left[u]`
    // holds the matched right vertex for `u` (or -1 if unmatched).
    int compute_maximum_matching()
    {
        int res = 0;
        while (build_alternating_layers())
        {
            for (int u = 0; u < left_count; ++u)
            {
                if (match_left[u] == -1 && augment_from_left(u))
                {
                    res++;
                }
            }
        }
        return res;
    }
};