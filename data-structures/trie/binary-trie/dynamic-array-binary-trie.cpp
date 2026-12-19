class BinaryTrie
{
public:
    vector<vector<int>> child;
    vector<bool> is_end;
    int node_cnt;

    BinaryTrie()
    {
        node_cnt = 1;
        child.assign(2, vector<int>(2, 0));
        is_end.assign(2, 0);
    }

    // Insert a number.
    void insert(int x)
    {
        int curr = 1;

        for (int bit = 30; bit >= 0; bit--)
        {
            int b = (x >> bit) & 1;

            if (child[curr][b] == 0)
            {
                int nxt = ++node_cnt;
                child.push_back(vector<int>(2, 0));
                is_end.push_back(0);
                child[curr][b] = nxt;
            }

            curr = child[curr][b];
        }

        is_end[curr] = true;
    }

    // Search for a number.
    bool search(int x)
    {
        int curr = 1;

        for (int bit = 30; bit >= 0; bit--)
        {
            int b = (x >> bit) & 1;

            if (child[curr][b] == 0)
                return false;

            curr = child[curr][b];
        }

        return is_end[curr];
    }

    // Find maximum XOR with x.
    int max_xor(int x)
    {
        int curr = 1;
        int ans = 0;

        for (int bit = 30; bit >= 0; bit--)
        {
            int b = (x >> bit) & 1;
            int opposite = b ^ 1;

            if (child[curr][opposite])
            {
                ans |= (1 << bit);
                curr = child[curr][opposite];
            }
            else
            {
                curr = child[curr][b];
            }
        }

        return ans;
    }

    // Find minimum XOR with x.
    int min_xor(int x)
    {
        int curr = 1;
        int ans = 0;

        for (int bit = 30; bit >= 0; bit--)
        {
            int b = (x >> bit) & 1;
            int opposite = b ^ 1;

            if (child[curr][b])
            {
                curr = child[curr][b];
            }
            else
            {
                ans |= (1 << bit);
                curr = child[curr][opposite];
            }
        }

        return ans;
    }

    // Delete unnecessary nodes recursively.
    bool del(int curr, int x, int bit)
    {
        if (bit < 0)
        {
            if (!is_end[curr])
                return false;
            is_end[curr] = false;
        }
        else
        {
            int b = (x >> bit) & 1;
            int nxt = child[curr][b];

            if (nxt == 0)
                return false;

            if (del(nxt, x, bit - 1))
                child[curr][b] = 0;
        }

        if (is_end[curr])
            return false;

        for (int i = 0; i < 2; i++)
            if (child[curr][i] != 0)
                return false;

        return true;
    }

    // Delete a number.
    void delete_num(int x)
    {
        del(1, x, 30);
    }
};
