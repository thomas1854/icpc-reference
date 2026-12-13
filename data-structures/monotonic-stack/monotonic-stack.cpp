// Monotonic Stack - Time: O(N), Space: O(N)
// Computes index boundaries of nearest smaller/greater elements for each index i in [0, n-1]
template <typename T = int>
struct MonotonicStack
{
    int n;                                  // Array size
    vector<T> a;                            // Copy of input array
    vector<int> prev_less, next_less;       // Nearest strictly smaller element indices to left (-1 if none) and right (n if none)
    vector<int> prev_greater, next_greater; // Nearest strictly greater element indices to left (-1 if none) and right (n if none)

    MonotonicStack(const vector<T> &arr) : n(arr.size()), a(arr),
                                           prev_less(n, -1), next_less(n, n),
                                           prev_greater(n, -1), next_greater(n, n)
    {
        vector<int> st; // Monotonic index stack
        // Pop >= elements to set next_less; remaining top gives strict prev_less
        for (int i = 0; i < n; i++)
        {
            while (!st.empty() && a[st.back()] >= a[i])
            {
                next_less[st.back()] = i; // First index > st.back() with value <= a[st.back()]
                st.pop_back();
            }
            if (!st.empty())
                prev_less[i] = st.back(); // Last index < i with value < a[i] (else -1)
            st.push_back(i);
        }

        st.clear();
        // Pop <= elements to set next_greater; remaining top gives strict prev_greater
        for (int i = 0; i < n; i++)
        {
            while (!st.empty() && a[st.back()] <= a[i])
            {
                next_greater[st.back()] = i; // First index > st.back() with value >= a[st.back()]
                st.pop_back();
            }
            if (!st.empty())
                prev_greater[i] = st.back(); // Last index < i with value > a[i] (else -1)
            st.push_back(i);
        }
    }
};