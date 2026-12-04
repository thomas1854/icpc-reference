struct SegTree2d
{
    int rows, cols;
    vector<vector<int>> seg;

    // Identity value for the merge operation (0 is neutral for gcd).
    int neutral() const { return 0; }

    // Combines two values; update this function to change the query operation (e.g., min, max, gcd).
    int merge(int a, int b) const { return gcd(a, b); }

    // Create with grid dimensions: SegTree2d st(n, m);
    SegTree2d(int rows, int cols) : rows(rows), cols(cols)
    {
        seg = vector<vector<int>>(2 * rows, vector<int>(2 * cols, neutral()));
    }

    // Query inclusive subgrid [r1..r2] x [c1..c2] (0-indexed): st.qry(r1, c1, r2, c2);
    int query(int r1, int c1, int r2, int c2) const
    {
        int ret = neutral();
        int c1_base = c1 + cols, c2_base = c2 + cols;
        for (r1 += rows, r2 += rows; r1 <= r2; ++r1 /= 2, --r2 /= 2)
        {
            for (c1 = c1_base, c2 = c2_base; c1 <= c2; ++c1 /= 2, --c2 /= 2)
            {
                if ((r1 & 1) and (c1 & 1))
                    ret = merge(ret, seg[r1][c1]);
                if ((r1 & 1) and !(c2 & 1))
                    ret = merge(ret, seg[r1][c2]);
                if (!(r2 & 1) and (c1 & 1))
                    ret = merge(ret, seg[r2][c1]);
                if (!(r2 & 1) and !(c2 & 1))
                    ret = merge(ret, seg[r2][c2]);
            }
        }
        return ret;
    }

    // Point update at 0-indexed cell (r, c) with new value `val`: st.upd(r, c, val);
    void update(int r, int c, int val)
    {
        int c_leaf = c += cols;
        for (r += rows; r; r /= 2, c = c_leaf)
        {
            if (r >= rows)
                seg[r][c] = val;
            else
                seg[r][c] = merge(seg[2 * r][c], seg[2 * r + 1][c]);
            while (c /= 2)
                seg[r][c] = merge(seg[r][2 * c], seg[r][2 * c + 1]);
        }
    }
};