class Trie
{
public:
    bool isLeaf;
    Trie *children[26];

    Trie()
    {
        isLeaf = false;
        for (int i = 0; i < 26; i++)
            children[i] = nullptr;
    }

    // Insert a word.
    void insert(string& word)
    {
        Trie *curr = this;
        for (char c : word)
        {
            if (!curr->children[c - 'a'])
                curr->children[c - 'a'] = new Trie();

            curr = curr->children[c - 'a'];
        }
        curr->isLeaf = true;
    }

    // Search for a complete word.
    bool search(string& word)
    {
        Trie *curr = this;
        for (char c : word)
        {
            if (!curr->children[c - 'a'])
                return false;
            curr = curr->children[c - 'a'];
        }
        return curr->isLeaf;
    }

    // Check if a prefix exists.
    bool startsWith(string& prefix)
    {
        Trie *curr = this;
        for (char c : prefix)
        {
            if (!curr->children[c - 'a'])
                return false;
            curr = curr->children[c - 'a'];
        }
        return true;
    }

    // Delete unnecessary nodes recursively.
    bool del(Trie *curr, string &word, int idx)
    {
        if (idx == word.size())
        {
            if (!curr->isLeaf)
                return false;
            curr->isLeaf = false;
        }
        else
        {
            int c = word[idx] - 'a';

            if (!curr->children[c])
                return false;

            if (del(curr->children[c], word, idx + 1))
            {
                delete curr->children[c];
                curr->children[c] = nullptr;
            }
        }

        if (curr->isLeaf)
            return false;

        for (int i = 0; i < 26; i++)
            if (curr->children[i])
                return false;

        return true;
    }

    void deleteWord(string& word)
    {
        del(this, word, 0);
    }
};