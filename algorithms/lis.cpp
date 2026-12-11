int lisLength(const std::vector<int> &nums)
{
    std::vector<int> tails;
    tails.reserve(nums.size());

    for (int x : nums)
    {
        // Upper bound for longest non-decreasing subsequence
        auto it = std::lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end())
        {
            tails.push_back(x);
        }
        else
        {
            *it = x;
        }
    }
    return static_cast<int>(tails.size());
}

int main()
{
    std::vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
    std::cout << lisLength(nums) << '\n'; // 4 (e.g., 2, 3, 7, 101)
}


std::vector<int> buildLIS(const std::vector<int> &nums)
{
    int n = static_cast<int>(nums.size());
    std::vector<int> tailIdx;
    std::vector<int> parent(n, -1);

    for (int i = 0; i < n; ++i)
    {
        auto it = std::lower_bound(
            tailIdx.begin(), tailIdx.end(), nums[i],
            [&](int idx, int val)
            { return nums[idx] < val; });

        int pos = static_cast<int>(it - tailIdx.begin());
        if (pos > 0)
        {
            parent[i] = tailIdx[pos - 1];
        }

        if (it == tailIdx.end())
        {
            tailIdx.push_back(i);
        }
        else
        {
            *it = i;
        }
    }

    std::vector<int> lis;
    if (!tailIdx.empty())
    {
        for (int cur = tailIdx.back(); cur != -1; cur = parent[cur])
        {
            lis.push_back(nums[cur]);
        }
        std::reverse(lis.begin(), lis.end());
    }
    return lis;
}

int main()
{
    std::vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
    for (int x : buildLIS(nums))
    {
        std::cout << x << ' '; // 2 3 7 18
    }
    std::cout << '\n';
}