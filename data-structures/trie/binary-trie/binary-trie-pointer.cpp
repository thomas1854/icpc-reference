class BinaryTrie
{
public:
    bool isLeaf;
    BinaryTrie *children[2];

    BinaryTrie()
    {
        isLeaf = false;
        for (int i = 0; i < 2; i++)
            children[i] = nullptr;
    }

    // Insert a number.
    void insert(int x)
    {
        BinaryTrie *curr = this;
        for (int bit = 30; bit >= 0; bit--)
        {
            int b = (x >> bit) & 1;

            if (!curr->children[b])
                curr->children[b] = new BinaryTrie();

            curr = curr->children[b];
        }
        curr->isLeaf = true;
    }

    // Search for a number.
    bool search(int x)
    {
        BinaryTrie *curr = this;
        for (int bit = 30; bit >= 0; bit--)
        {
            int b = (x >> bit) & 1;

            if (!curr->children[b])
                return false;

            curr = curr->children[b];
        }
        return curr->isLeaf;
    }

    // Find maximum XOR with x.
    int max_xor(int x)
    {
        BinaryTrie *curr = this;
        int ans = 0;

        for (int bit = 30; bit >= 0; bit--)
        {
            int b = (x >> bit) & 1;
            int opposite = b ^ 1;

            if (curr->children[opposite])
            {
                ans |= (1 << bit);
                curr = curr->children[opposite];
            }
            else
            {
                curr = curr->children[b];
            }
        }

        return ans;
    }

    // Find minimum XOR with x.
    int min_xor(int x)
    {
        BinaryTrie *curr = this;
        int ans = 0;

        for (int bit = 30; bit >= 0; bit--)
        {
            int b = (x >> bit) & 1;
            int opposite = b ^ 1;

            if (curr->children[b])
            {
                curr = curr->children[b];
            }
            else
            {
                ans |= (1 << bit);
                curr = curr->children[opposite];
            }
        }

        return ans;
    }

    // Delete unnecessary nodes recursively.
    bool del(BinaryTrie *curr, int x, int bit)
    {
        if (bit < 0)
        {
            if (!curr->isLeaf)
                return false;
            curr->isLeaf = false;
        }
        else
        {
            int b = (x >> bit) & 1;

            if (!curr->children[b])
                return false;

            if (del(curr->children[b], x, bit - 1))
            {
                delete curr->children[b];
                curr->children[b] = nullptr;
            }
        }

        if (curr->isLeaf)
            return false;

        for (int i = 0; i < 2; i++)
            if (curr->children[i])
                return false;

        return true;
    }

    // Delete a number.
    void delete_num(int x)
    {
        del(this, x, 30);
    }
};
