class Trie
{
private:
    vector<vector<int>> child; // child[u][c]: node id reached from u via char c (0 = none)
    vector<int> prefix_count;  // prefix_count[u]: how many words pass through node u
    vector<bool> is_end;       // is_end[u]: true if a word ends at node u
    int node_cnt;              // total allocated nodes so far

public:
    // Allocate space for up to max_nodes nodes; root starts at index 1
    Trie(int max_nodes)
    {
        child.assign(max_nodes + 5, vector<int>(26, 0));
        prefix_count.assign(max_nodes + 5, 0);
        is_end.assign(max_nodes + 5, false);
        node_cnt = 1; // Root starts at 1
    }

    // Insert a word into the Trie
    void insert(const string &s)
    {
        int cur = 1;
        for (char ch : s)
        {
            int idx = ch - 'a';
            if (child[cur][idx] == 0)
            {
                child[cur][idx] = ++node_cnt; // Create new node
            }
            cur = child[cur][idx];
            prefix_count[cur]++; // Increment prefix count at node
        }
        is_end[cur] = true; // Mark end of word
    }

    // Search for an exact complete word
    bool search(const string &s)
    {
        int cur = 1;
        for (char ch : s)
        {
            int idx = ch - 'a';
            if (child[cur][idx] == 0)
                return false; // Missing character
            cur = child[cur][idx];
        }
        return is_end[cur]; // True only if marked as a complete word
    }

    // Count how many inserted words start with prefix s
    int count_prefix(const string &s)
    {
        int cur = 1;
        for (char ch : s)
        {
            int idx = ch - 'a';
            if (child[cur][idx] == 0)
                return 0; // Prefix not found
            cur = child[cur][idx];
        }
        return prefix_count[cur]; // Number of words sharing this prefix
    }

    // Remove a word (and unmark its end); returns true if found and deleted
    bool erase(const string &s)
    {
        if (!search(s))
            return false; // Word does not exist

        int cur = 1;
        for (char ch : s)
        {
            int idx = ch - 'a';
            cur = child[cur][idx];
            prefix_count[cur]--; // Decrement prefix count along path
        }
        is_end[cur] = false; // Unmark end of word
        return true;
    }
};