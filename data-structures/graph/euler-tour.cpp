int tin[MAXN], tout[MAXN]; // entry and exit times
int flat[MAXN];          // node at each tour index
int timer_cnt = 0;

void dfs_subtree(int u, int p) {
    tin[u] = ++timer_cnt; // 1-indexed (use timer_cnt++ for 0-indexed)
    flat[tin[u]] = u;

    for (int v : adj[u]) {
        if (v == p) continue;
        dfs_subtree(v, u);
    }

    tout[u] = timer_cnt; // last index inside u's subtree
}

// Subtree of u is flat[tin[u] .. tout[u]]
// Subtree size of u is tout[u] - tin[u] + 1
// Is u an ancestor of v? tin[u] <= tin[v] && tout[v] <= tout[u]
