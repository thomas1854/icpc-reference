function<void(int)> dfs = [&](int u)
{
    visited[u] = 1;
    st.push_back(u);

    int v = p[u];

    if (visited[v] == 0)
        dfs(v);
    else if (visited[v] == 1)
    {
        for (int i = st.size() - 1; i >= 0; i--)
        {
            on_cycle[st[i]] = 1;
            if (st[i] == v)
                break;
        }
    }

    visited[u] = 2;
    st.pop_back();
};