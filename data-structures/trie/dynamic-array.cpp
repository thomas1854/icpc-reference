class Trie
{
public:
    vector<vector<int>> child;
    vector<bool> is_end;
    int node_cnt;

    Trie()
    {
        node_cnt = 1;
        child.assign(2, vector<int>(26, 0));
        is_end.assign(2, 0);
    }

    // Insert a word.
    void insert(string& word)
    {
        int curr = 1;
        for (char ch : word)
        {
            int idx = ch - 'a';
            if (child[curr][idx] == 0)
            {
                int nxt = ++node_cnt;
                child.push_back(vector<int>(26, 0));
                is_end.push_back(0);
                child[curr][idx] = nxt;
            }
            curr = child[curr][idx];
        }
        is_end[curr] = true;
    }

    // Search for a complete word.
    bool search(string& word)
    {
        int curr = 1;
        for (char ch : word)
        {
            int idx = ch - 'a';
            if (child[curr][idx] == 0)
                return false;
            curr = child[curr][idx];
        }
        return is_end[curr];
    }

    // Check if a prefix exists.
    bool startsWith(string& prefix)
    {
        int curr = 1;
        for (char ch : prefix)
        {
            int idx = ch - 'a';
            if (child[curr][idx] == 0)
                return false;
            curr = child[curr][idx];
        }
        return true;
    }

    // Delete unnecessary nodes recursively.
    bool del(int curr, string &word, int idx)
    {
        if (idx == word.size())
        {
            if (!is_end[curr])
                return false;
            is_end[curr] = false;
        }
        else
        {
            int c = word[idx] - 'a';
            int nxt = child[curr][c];

            if (nxt == 0)
                return false;

            if (del(nxt, word, idx + 1))
                child[curr][c] = 0;
        }

        if (is_end[curr])
            return false;

        for (int i = 0; i < 26; i++)
            if (child[curr][i] != 0)
                return false;

        return true;
    }

    // Delete a word.
    void deleteWord(string& word)
    {
        del(1, word, 0);
    }
};