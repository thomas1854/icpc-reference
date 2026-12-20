struct SparseTable2D
{
    using T = int32_t;
    static constexpr int B = 8;
    int n, m, bn, LGx, LGy;
    vector<T> row, blk;
    vector<int> lg;

    inline T merge(T a, T b) const { return std::gcd(a, b); } // غيّر العملية هنا (min, max, gcd, ...)

    inline size_t ir(int k, int i, int j) const { return ((size_t)k * n + i) * m + j; }
    inline size_t ib(int kx, int ky, int i, int j) const { return (((size_t)kx * LGy + ky) * bn + i) * m + j; }

    SparseTable2D() = default;

    SparseTable2D(const vector<vector<T>>& a)
    {
        n = a.size(), m = a[0].size(), bn = n / B;
        LGy = 32 - __builtin_clz(m);
        LGx = bn ? 32 - __builtin_clz(bn) : 0;

        int mx = max(bn, m);
        lg.assign(mx + 1, 0);
        for (int i = 2; i <= mx; ++i) lg[i] = lg[i / 2] + 1;

        row.resize((size_t)LGy * n * m);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                row[ir(0, i, j)] = a[i][j];

        for (int k = 1; k < LGy; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j + (1 << k) <= m; ++j)
                    row[ir(k, i, j)] = merge(row[ir(k - 1, i, j)], row[ir(k - 1, i, j + (1 << (k - 1)))]);

        if (!bn) return;
        blk.resize((size_t)LGx * LGy * bn * m);
        for (int bi = 0; bi < bn; ++bi)
            for (int j = 0; j < m; ++j)
            {
                T v = a[bi * B][j];
                for (int r = 1; r < B; ++r) v = merge(v, a[bi * B + r][j]);
                blk[ib(0, 0, bi, j)] = v;
            }

        for (int ky = 1; ky < LGy; ++ky)
            for (int bi = 0; bi < bn; ++bi)
                for (int j = 0; j + (1 << ky) <= m; ++j)
                    blk[ib(0, ky, bi, j)] = merge(blk[ib(0, ky - 1, bi, j)],
                                                  blk[ib(0, ky - 1, bi, j + (1 << (ky - 1)))]);

        for (int kx = 1; kx < LGx; ++kx)
            for (int ky = 0; ky < LGy; ++ky)
                for (int bi = 0; bi + (1 << kx) <= bn; ++bi)
                    for (int j = 0; j + (1 << ky) <= m; ++j)
                        blk[ib(kx, ky, bi, j)] = merge(blk[ib(kx - 1, ky, bi, j)],
                                                       blk[ib(kx - 1, ky, bi + (1 << (kx - 1)), j)]);
    }

    inline T qry_row(int i, int y1, int y2) const
    {
        int k = lg[y2 - y1 + 1];
        return merge(row[ir(k, i, y1)], row[ir(k, i, y2 - (1 << k) + 1)]);
    }

    T query(int x1, int y1, int x2, int y2) const
    {
        if (x2 - x1 + 1 < 2 * B)
        {
            T res = qry_row(x1, y1, y2);
            for (int i = x1 + 1; i <= x2; ++i) res = merge(res, qry_row(i, y1, y2));
            return res;
        }
        int bx1 = (x1 + B - 1) / B, bx2 = (x2 + 1) / B - 1;
        int kx = lg[bx2 - bx1 + 1], ky = lg[y2 - y1 + 1];
        int sx = 1 << kx, sy = 1 << ky;

        T res = merge(
            merge(blk[ib(kx, ky, bx1, y1)], blk[ib(kx, ky, bx2 - sx + 1, y1)]),
            merge(blk[ib(kx, ky, bx1, y2 - sy + 1)], blk[ib(kx, ky, bx2 - sx + 1, y2 - sy + 1)])
        );
        for (int i = x1; i < bx1 * B; ++i) res = merge(res, qry_row(i, y1, y2));
        for (int i = (bx2 + 1) * B; i <= x2; ++i) res = merge(res, qry_row(i, y1, y2));
        return res;
    }
};
