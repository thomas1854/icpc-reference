/**
 * Node in the palindromic tree (Eertree).
 * Fields:
 * - `length`: length of the palindrome represented by this node (-1 for odd root, 0 for even root).
 * - `suffix_link`: index of the longest proper palindromic suffix node (-1 for odd root).
 * - `next`: array mapping each lowercase letter ('a'..'z') to the child node index formed by wrapping this palindrome with that character on both ends.
 * - `last_visit_id`: most recent `query_id` that visited this node while updating distinct-string counts.
 * - `distinct_string_count`: number of distinct inserted strings (`query_id` values) that contain this palindrome.
 */

/*
    How to use:
    - Construct PalindromicTree pt; — initializes the tree with odd root 0 and even root 1 (returns nothing; constructor).

    - Call pt.insert(str, id) for each string using a unique positive id per string — resets last_node to 1 and extends the tree over str (text and length continue accumulating across calls; returns nothing).

    - After insertions, inspect pt.nodes[i].distinct_string_count (returns int: number of distinct strings containing palindrome i) and pt.nodes[i].length (returns int: palindrome length) for i >= 2, skipping sentinel roots 0 and 1.
*/
struct PalindromeNode
{
    int length = 0;
    int suffix_link = 0;
    array<int, ALPHABET_SIZE> next = {};
    int last_visit_id = 0;
    int distinct_string_count = 0;
};

/**
 * Palindromic tree (Eertree) tracking distinct palindromic substrings across inserted strings.
 * Variables & arrays:
 * - `text`: string holding the appended characters processed so far.
 * - `length`: current number of characters appended to `text`.
 * - `last_node`: index of the node representing the longest palindromic suffix of the current `text`.
 * - `nodes`: vector containing all `PalindromeNode` entries (index 0 = odd-length root, index 1 = even-length root, index >= 2 = discovered palindromes).
 */
struct PalindromicTree
{
#define CHAR_INDEX(ch) ((ch) - 'a')

    string text;
    int length, last_node;
    vector<PalindromeNode> nodes;

    /**
     * Initializes the tree with the odd-length root (node 0, len = -1) and even-length root (node 1, len = 0).
     * Takes: nothing.
     * Returns: nothing (constructor).
     * How it works: Appends both sentinel roots to `nodes` and sets `last_node` to the even root (1).
     */
    PalindromicTree()
    {
        text = "";
        length = 0;
        nodes.emplace_back();
        nodes.back().length = -1;
        nodes.back().suffix_link = -1;
        nodes.emplace_back();
        last_node = 1;
    }

    /**
     * Appends one character to the active string and updates palindromic nodes and counts.
     * Takes: `ch` (lowercase character to append), `query_id` (identifier for the current string/query).
     * Returns: nothing.
     * How it works: Walks suffix links from `last_node` to find the longest suffix palindrome mirrored by `ch`, creates a new node and its suffix link if absent, updates `last_node` and `length`, then walks suffix links from the new/existing node once per `query_id` to increment `distinct_string_count`.
     */
    void extend(char ch, int query_id)
    {
        text += ch;
        int cur = last_node;
        while (true)
        {
            if (length - 1 - nodes[cur].length >= 0 && text[length - 1 - nodes[cur].length] == ch)
                break;
            cur = nodes[cur].suffix_link;
        }

        int child = nodes[cur].next[CHAR_INDEX(ch)];
        if (!child)
        {
            child = nodes.size();
            nodes.emplace_back();
            nodes[cur].next[CHAR_INDEX(ch)] = child;
            nodes[child].length = nodes[cur].length + 2;
            if (nodes[child].length == 1)
            {
                nodes[child].suffix_link = 1;
            }
            else
            {
                cur = nodes[cur].suffix_link;
                while (true)
                {
                    if (text[length - 1 - nodes[cur].length] == ch)
                        break;
                    cur = nodes[cur].suffix_link;
                }
                nodes[child].suffix_link = nodes[cur].next[CHAR_INDEX(ch)];
            }
        }
        last_node = child;
        ++length;

        while (~child && nodes[child].last_visit_id != query_id)
        {
            nodes[child].last_visit_id = query_id;
            ++nodes[child].distinct_string_count;
            child = nodes[child].suffix_link;
        }
    }

    /**
     * Inserts an entire string into the tree under a given identifier.
     * Takes: `pattern` (input string to insert), `query_id` (identifier associated with this string must be positive ( >= 1 )).
     * Returns: nothing.
     * How it works: Resets `last_node` to the even root (1) and calls `extend` on each character of `pattern`.
     */
    void insert(const string &pattern, int query_id)
    {
        last_node = 1;
        for (const char &ch : pattern)
            extend(ch, query_id);
    }

#undef CHAR_INDEX
};