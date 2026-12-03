using Row = vector<int>;
using Matrix = vector<Row>;

Matrix mul(Matrix& a, Matrix& b)
{
    int n = a.size(), m = a[0].size(), k = b[0].size();
    Matrix res(n, Row(k));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < k; j++)
        {
            for (int l = 0; l < m; l++)
            {
                res[i][j] += 1ll * a[i][l] * b[l][j] % mod;
                if (res[i][j] >= mod)res[i][j] -= mod;
            }
        }
    }
    return res;
}

Matrix power(Matrix& a, int64_t p)
{
    int n = a.size();
    Matrix res(n, Row(n));
    for (int i = 0; i < n; i++)res[i][i] = 1;
    while (p > 0)
    {
        if (p & 1) { res = mul(res, a); }
        a = mul(a, a);
        p >>= 1;
    }
    return res;
}
///////////////////////////////////////////////

vector<Matrix> pows(32, Matrix());

void pre(Matrix& a)
{
    pows[0] = a;
    for (int i = 1; i < 32; i++)
    {
        pows[i] = mul(pows[i - 1], pows[i - 1]);
    }
}

Row nmul(Row& a, Matrix& b)
{
    int n = b.size();
    Row res(n);
    for (int i = 0; i < n; i++)
    {
        if (a[i] == 0)continue;
        for (int j = 0; j < n; j++)
        {
            res[j] = (res[j] % mod + (a[i] % mod * b[i][j] % mod) % mod) % mod;
        }
    }
    return res;
}

Matrix mmul(Matrix& a, Matrix& b) // get shortest path
{
    int n = a.size(), m = a[0].size(), k = b[0].size();
    Matrix res(n, Row(k, 2e18));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < k; j++)
        {
            for (int l = 0; l < m; l++)
            {
                if (a[i][l] != 2e18 && b[l][j] != 2e18)
                    res[i][j] = min(res[i][j], a[i][l] + b[l][j]);
            }
        }
    }
    return res;
}

Matrix mpower(Matrix& a, int64_t p) // power for shortest path
{
    int n = a.size();
    Matrix res(n, Row(n));
    for (int i = 0; i < n; i++)res[i][i] = 1;
    while (p > 0)
    {
        if (p & 1) { res = mmul(res, a); }
        a = mmul(a, a);
        p >>= 1;
    }
    return res;
}

