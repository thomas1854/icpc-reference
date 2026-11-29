class DSU
{
private:
    vector<int> parent, sizes;
    vector<pair<int&, int>> history;
public:
    DSU(int size) : parent(size + 1, 1), sizes(size + 1, 1)
    {
        iota(parent.begin(), parent.end(), 0);
    }

    int find_set(int v)
    {
        if (v == parent[v]) return v;
        return parent[v] = find_set(parent[v]);
    }

    void union_sets(int a, int b)
    {
        a = find_set(a);
        b = find_set(b);
        if (a != b)
        {
            if (sizes[a] < sizes[b]) swap(a, b);
            history.push_back({parent[b], parent[b]});
            history.push_back({sizes[a], sizes[a]});
            parent[b] = a;
            sizes[a] += sizes[b];
        }
    }

    void rollback()
    {
        history.back().first = history.back().second;
        history.pop_back();
        history.back().first = history.back().second;
        history.pop_back();
    }
};
