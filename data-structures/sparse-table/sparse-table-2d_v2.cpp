// Static 2D range-query structure for idempotent operations over square subgrids.
struct SparseTable2D
{
    int rows, cols, max_k;
    vector<int> log2_val;
    vector<int> data;

    // Defines how two adjacent or overlapping values are combined (e.g., gcd, min, max).
    static int merge(int a, int b)
    {
        return gcd(a, b);
    }

    // Constructs the table from a 2D grid and precomputes structures for O(1) queries.
    explicit SparseTable2D(const vector<vector<int>> &grid)
        : rows((int)grid.size()),
          cols(rows ? (int)grid[0].size() : 0),
          log2_val(max(rows, cols) + 2, 0)
    {
        for (int i = 2; i < (int)log2_val.size(); ++i)
        {
            log2_val[i] = log2_val[i / 2] + 1;
        }

        int min_dim = min(rows, cols);
        max_k = min_dim > 0 ? log2_val[min_dim] + 1 : 0;
        data.assign((size_t)rows * cols * max_k, 0);

        build(grid);
    }

    // Accesses the stored value for a power-of-two square starting at (r, c) with exponent k.
    int &at(int r, int c, int k)
    {
        return data[((size_t)r * cols + c) * max_k + k];
    }

    // Read-only access to the stored value for a power-of-two square starting at (r, c) with exponent k.
    int at(int r, int c, int k) const
    {
        return data[((size_t)r * cols + c) * max_k + k];
    }

    // Populates all precomputed power-of-two square blocks from the input grid.
    void build(const vector<vector<int>> &grid)
    {
        for (int r = 0; r < rows; ++r)
        {
            for (int c = 0; c < cols; ++c)
            {
                at(r, c, 0) = grid[r][c];
            }
        }

        for (int k = 1; k < max_k; ++k)
        {
            int half = 1 << (k - 1);
            int side = 1 << k;

            for (int r = 0; r + side <= rows; ++r)
            {
                for (int c = 0; c + side <= cols; ++c)
                {
                    int top_left = at(r, c, k - 1);
                    int bottom_left = at(r + half, c, k - 1);
                    int top_right = at(r, c + half, k - 1);
                    int bottom_right = at(r + half, c + half, k - 1);

                    int left_merged = merge(top_left, bottom_left);
                    int right_merged = merge(top_right, bottom_right);
                    at(r, c, k) = merge(left_merged, right_merged);
                }
            }
        }
    }

    // Returns the merged result over a `size x size` square with top-left corner at (start_r, start_c).
    int query(int start_r, int start_c, int size) const
    {
        int k = log2_val[size];
        int offset = size - (1 << k);
        int end_r = start_r + offset;
        int end_c = start_c + offset;

        int top_left = at(start_r, start_c, k);
        int bottom_left = at(end_r, start_c, k);
        int top_right = at(start_r, end_c, k);
        int bottom_right = at(end_r, end_c, k);

        int left_merged = merge(top_left, bottom_left);
        int right_merged = merge(top_right, bottom_right);
        return merge(left_merged, right_merged);
    }
};