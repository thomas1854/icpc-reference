/**
 * A Range Minimum Query (RMQ) Sparse Table implementation for integers.
 *
 * Provides O(1) static range minimum value and minimum index queries
 * after an O(n log n) preprocessing time.
 * Input ranges for queries are 1-indexed and inclusive.
 */
class SparseTable
{
private:
    std::vector<int> lg2;
    std::vector<std::vector<int>> dp; // Stores the minimum value in intervals
    std::vector<std::vector<int>> it; // Stores the index of the minimum value

public:
    // Constructor builds the sparse table from an array
    SparseTable(const std::vector<int> &arr)
    {
        int n = arr.size();
        if (n == 0)
            return;

        // Precompute log values for O(1) query lookups
        lg2.assign(n + 1, 0);
        for (int i = 2; i <= n; i++)
        {
            lg2[i] = lg2[i / 2] + 1;
        }

        int p = lg2[n];
        it.assign(p + 1, std::vector<int>(n, 0));
        dp.assign(p + 1, std::vector<int>(n, 0));

        // Base case: intervals of length 1 (2^0)
        for (int i = 0; i < n; i++)
        {
            dp[0][i] = arr[i];
            it[0][i] = i;
        }

        // Compute table entries for power-of-two intervals
        for (int i = 1; i <= p; i++)
        {
            for (int j = 0; j + (1 << i) <= n; j++)
            {
                int left = dp[i - 1][j];
                int right = dp[i - 1][j + (1 << (i - 1))];

                dp[i][j] = std::min(left, right);

                if (left <= right)
                {
                    it[i][j] = it[i - 1][j];
                }
                else
                {
                    it[i][j] = it[i - 1][j + (1 << (i - 1))];
                }
            }
        }
    }

    // O(1) Query for the minimum value in the 1-indexed range [l, r]
    int minQuery(int l, int r)
    {
        l--;
        r--; // Convert to 0-based indexing
        int len = r - l + 1;
        int p = lg2[len];

        int left = dp[p][l];
        int right = dp[p][r - (1 << p) + 1];

        return std::min(left, right);
    }
    // O(1) Query for the 1-based index of the minimum element in range [l, r]
    int minIndexQuery(int l, int r)
    {
        l--;
        r--; // Convert to 0-based indexing
        int len = r - l + 1;
        int p = lg2[len];

        int left = dp[p][l];
        int right = dp[p][r - (1 << p) + 1];

        if (left <= right)
        {
            return it[p][l] + 1; // Return back as 1-indexed
        }
        else
        {
            return it[p][r - (1 << p) + 1] + 1; // Return back as 1-indexed
        }
    }
};
