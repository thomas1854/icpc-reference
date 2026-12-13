#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

#define int long long

/*
===========================================================
PBDS ORDERED SET / ORDERED MULTISET CHEAT SHEET
===========================================================

tree<Key, Mapped, Compare, Tag, Node_Update>

Key:
    The type of each element.

Mapped:
    null_type for set-like containers.
    Other types can be used to create map-like containers.

Compare:
    Ordering comparator, usually less<T>.

Tag:
    rb_tree_tag -> Red-Black Tree.

Node_Update:
    tree_order_statistics_node_update
    Enables:
        find_by_order()
        order_of_key()
*/
/*
===========================================================
1. ORDERED SET
===========================================================

Stores UNIQUE values in sorted order.

Example:
    Insert:  5, 2, 8, 2
    Content: 2, 5, 8
*/

typedef tree<
    int,                            // Key
    null_type,                      // No mapped value -> set
    less<int>,                      // Ascending order
    rb_tree_tag,                    // Red-Black Tree
    tree_order_statistics_node_update
> ordered_set;

/*
===========================================================
2. ORDERED MULTISET
===========================================================

Allows DUPLICATE values.

PBDS itself does not directly support duplicates,
so we use pair<value, unique_id>.

Example:
    Insert: (5,0), (2,1), (5,2)

    Sorted:
        (2,1)
        (5,0)
        (5,2)

    Therefore the actual values are:
        2, 5, 5
*/

typedef tree<
    pair<int, int>,                 // {value, unique_id}
    null_type,
    less<pair<int, int>>,
    rb_tree_tag,
    tree_order_statistics_node_update
> ordered_multiset;
 
/*
===========================================================
3. ORDERED SET - DESCENDING
===========================================================

Values are stored in decreasing order.

Example:
    Insert: 2, 8, 5

    Content:
        8, 5, 2
*/

typedef tree<
    int,
    null_type,
    greater<int>,
    rb_tree_tag,
    tree_order_statistics_node_update
> ordered_set_desc;


/*
 
===========================================================
4. ORDERED MULTISET - DESCENDING
===========================================================

Duplicates allowed and sorted descending.
*/

typedef tree<
    pair<int, int>,
    null_type,
    greater<pair<int, int>>,
    rb_tree_tag,
    tree_order_statistics_node_update
> ordered_multiset_desc;


 
/*
===========================================================
BASIC API
===========================================================
*/

void ordered_set_api() {

    ordered_set os;

    // -------------------------------------------------------
    // insert(value)
    //
    // Inserts value into the tree.
    //
    // Parameter:
    //     value -> element to insert
    //
    // Return:
    //     pair<iterator, bool>
    //
    //     iterator -> points to the inserted/existing element
    //     bool     -> true if insertion happened
    //                 false if value already existed
    // -------------------------------------------------------

    os.insert(10);
    os.insert(20);


    // -------------------------------------------------------
    // erase(value)
    //
    // Removes the element equal to value.
    //
    // Parameter:
    //     value -> element to remove
    //
    // Return:
    //     size_type
    //
    //     Number of elements erased.
    //     Usually 0 or 1 for ordered_set.
    // -------------------------------------------------------

    os.erase(10);


    // -------------------------------------------------------
    // erase(iterator)
    //
    // Removes the element pointed to by iterator.
    //
    // Parameter:
    //     iterator -> iterator pointing to an element
    //
    // Return:
    //     iterator to the element after the erased element
    // -------------------------------------------------------

    auto it = os.find(20);

    if (it != os.end())
        os.erase(it);


    // -------------------------------------------------------
    // find(value)
    //
    // Searches for an exact value.
    //
    // Parameter:
    //     value -> value to search for
    //
    // Return:
    //     iterator to value if found
    //     end() if not found
    // -------------------------------------------------------

    os.insert(100);

    auto pos = os.find(100);

    if (pos != os.end()) {
        cout << *pos << '\n';
    }


    // -------------------------------------------------------
    // lower_bound(value)
    //
    // Finds the first element >= value.
    //
    // Parameter:
    //     value -> value to compare against
    //
    // Return:
    //     iterator to first element >= value
    //     end() if no such element exists
    //
    // Example:
    //     os = {10, 20, 30}
    //     lower_bound(15) -> iterator to 20
    // -------------------------------------------------------

    auto lb = os.lower_bound(15);


    // -------------------------------------------------------
    // upper_bound(value)
    //
    // Finds the first element > value.
    //
    // Parameter:
    //     value -> value to compare against
    //
    // Return:
    //     iterator to first element > value
    //     end() if no such element exists
    //
    // Example:
    //     os = {10, 20, 30}
    //     upper_bound(20) -> iterator to 30
    // -------------------------------------------------------

    auto ub = os.upper_bound(20);


    // -------------------------------------------------------
    // order_of_key(value)
    //
    // Counts how many elements are strictly smaller than value.
    //
    // Parameter:
    //     value -> value to compare against
    //
    // Return:
    //     int / size_type
    //     Number of elements strictly smaller than value.
    //
    // Example:
    //     os = {10, 20, 30}
    //
    //     order_of_key(10) -> 0
    //     order_of_key(20) -> 1
    //     order_of_key(25) -> 2
    //     order_of_key(100) -> 3
    // -------------------------------------------------------

    int count_smaller = os.order_of_key(25);


    // -------------------------------------------------------
    // find_by_order(k)
    //
    // Returns an iterator to the element at 0-based index k
    // in sorted order.
    //
    // Parameter:
    //     k -> 0-based index
    //
    // Return:
    //     iterator to kth smallest element
    //
    //     If k >= size(), returns end().
    //
    // Example:
    //     os = {10, 20, 30}
    //
    //     find_by_order(0) -> 10
    //     find_by_order(1) -> 20
    //     find_by_order(2) -> 30
    //     find_by_order(3) -> end()
    // -------------------------------------------------------

    auto kth = os.find_by_order(1);

    if (kth != os.end()) {
        cout << *kth << '\n';
    }


    // -------------------------------------------------------
    // size()
    //
    // Returns number of elements currently stored.
    //
    // Parameters:
    //     None
    //
    // Return:
    //     size_type -> number of elements
    // -------------------------------------------------------

    int n = os.size();


    // -------------------------------------------------------
    // empty()
    //
    // Checks whether the tree contains no elements.
    //
    // Parameters:
    //     None
    //
    // Return:
    //     true  -> container is empty
    //     false -> container is not empty
    // -------------------------------------------------------

    bool is_empty = os.empty();


    // -------------------------------------------------------
    // clear()
    //
    // Removes ALL elements.
    //
    // Parameters:
    //     None
    //
    // Return:
    //     void
    // -------------------------------------------------------

    os.clear();


    // -------------------------------------------------------
    // begin()
    //
    // Returns iterator to the smallest element.
    //
    // Return:
    //     iterator
    // -------------------------------------------------------

    auto first = os.begin();


    // -------------------------------------------------------
    // end()
    //
    // Returns iterator representing the position AFTER
    // the last element.
    //
    // It must NOT be dereferenced.
    //
    // Return:
    //     iterator
    // -------------------------------------------------------

    auto last = os.end();
}

/*
===========================================================
ORDERED MULTISET API
===========================================================

Remember:

ordered_multiset stores:

    pair<value, unique_id>

So:

    {5, 0}
    {5, 1}
    {5, 2}

represents:

    5, 5, 5
*/

void ordered_multiset_api() {

    ordered_multiset oms;

    int id = 0;


    // -------------------------------------------------------
    // INSERT
    //
    // Insert {value, unique_id}.
    //
    // The unique ID makes duplicate values different keys.
    // -------------------------------------------------------

    oms.insert({5, id++});
    oms.insert({5, id++});
    oms.insert({10, id++});


    // -------------------------------------------------------
    // FIND KTH ELEMENT
    //
    // find_by_order(k)
    //
    // Returns iterator to kth element (0-based).
    //
    // Since each key is pair<int,int>, use:
    //
    //     iterator->first
    //
    // to get the actual value.
    // -------------------------------------------------------

    auto it = oms.find_by_order(1);

    if (it != oms.end()) {
        int value = it->first;
        int unique_id = it->second;
    }


    // -------------------------------------------------------
    // COUNT ELEMENTS STRICTLY LESS THAN x
    //
    // order_of_key({x, -INF})
    //
    // Using a very small second value ensures that ALL pairs
    // with first == x are considered >= the key.
    //
    // Example:
    //
    // oms = {5, 5, 10}
    //
    // order_of_key({5, -INF}) -> 0
    // order_of_key({10, -INF}) -> 2
    // -------------------------------------------------------

    int less_than_x =
        oms.order_of_key({5, LLONG_MIN});


    // -------------------------------------------------------
    // COUNT ELEMENTS <= x
    //
    // order_of_key({x, INF})
    //
    // This counts all elements whose value is <= x.
    //
    // Example:
    //
    // oms = {5, 5, 10}
    //
    // order_of_key({5, INF}) -> 2
    // -------------------------------------------------------

    int less_equal_x =
        oms.order_of_key({5, LLONG_MAX});


    // -------------------------------------------------------
    // COUNT OCCURRENCES OF x
    //
    // count(x) is NOT directly available because PBDS tree
    // does not provide multiset::count().
    //
    // Instead:
    //
    //     count(x)
    //     =
    //     number <= x
    //     -
    //     number < x
    // -------------------------------------------------------

    int count_x =
        oms.order_of_key({5, LLONG_MAX})
        -
        oms.order_of_key({5, LLONG_MIN});


    // -------------------------------------------------------
    // FIND FIRST ELEMENT >= x
    //
    // lower_bound({x, LLONG_MIN})
    //
    // Returns iterator to the first pair whose value >= x.
    // -------------------------------------------------------

    auto lower =
        oms.lower_bound({5, LLONG_MIN});


    // -------------------------------------------------------
    // FIND FIRST ELEMENT > x
    //
    // upper_bound({x, LLONG_MAX})
    //
    // Returns iterator to the first pair whose value > x.
    // -------------------------------------------------------

    auto upper =
        oms.upper_bound({5, LLONG_MAX});


    // -------------------------------------------------------
    // ERASE ONE OCCURRENCE
    //
    // First find one specific pair, then erase it.
    // -------------------------------------------------------

    auto occurrence = oms.lower_bound({5, LLONG_MIN});

    if (occurrence != oms.end() && occurrence->first == 5) {
        oms.erase(occurrence);
    }


    // -------------------------------------------------------
    // ERASE ALL OCCURRENCES OF x
    //
    // Find the range [lower_bound, upper_bound]
    // and erase each occurrence.
    // -------------------------------------------------------

    auto l = oms.lower_bound({5, LLONG_MIN});
    auto r = oms.upper_bound({5, LLONG_MAX});

    oms.erase(l, r);
}


/*
===========================================================
USEFUL WRAPPER FUNCTIONS FOR ORDERED MULTISET
===========================================================

These functions make ordered_multiset behave more like
std::multiset.
*/

class OrderedMultiSet {

private:

    // {value, unique_id}
    tree<
        pair<int, int>,
        null_type,
        less<pair<int, int>>,
        rb_tree_tag,
        tree_order_statistics_node_update
    > t;

    int id = 0;

public:

    // -------------------------------------------------------
    // insert(x)
    //
    // Inserts one occurrence of x.
    //
    // Parameter:
    //     x -> value to insert
    //
    // Return:
    //     void
    // -------------------------------------------------------

    void insert(int x) {
        t.insert({x, id++});
    }


    // -------------------------------------------------------
    // erase_one(x)
    //
    // Removes ONE occurrence of x.
    //
    // Parameter:
    //     x -> value to remove
    //
    // Return:
    //     void
    // -------------------------------------------------------

    void erase_one(int x) {

        auto it = t.lower_bound({x, LLONG_MIN});

        if (it != t.end() && it->first == x) {
            t.erase(it);
        }
    }


    // -------------------------------------------------------
    // count(x)
    //
    // Counts how many occurrences of x exist.
    //
    // Parameter:
    //     x -> value to count
    //
    // Return:
    //     number of occurrences of x
    // -------------------------------------------------------

    int count(int x) {

        return t.order_of_key({x, LLONG_MAX})
             - t.order_of_key({x, LLONG_MIN});
    }


    // -------------------------------------------------------
    // size()
    //
    // Return:
    //     Total number of elements, including duplicates.
    // -------------------------------------------------------

    int size() {
        return t.size();
    }


    // -------------------------------------------------------
    // empty()
    //
    // Return:
    //     true if empty
    //     false otherwise
    // -------------------------------------------------------

    bool empty() {
        return t.empty();
    }


    // -------------------------------------------------------
    // kth(k)
    //
    // Returns kth smallest value.
    //
    // Parameter:
    //     k -> 0-based index
    //
    // Return:
    //     kth smallest value
    //
    // WARNING:
    //     k must be < size().
    // -------------------------------------------------------

    int kth(int k) {

        return t.find_by_order(k)->first;
    }


    // -------------------------------------------------------
    // count_less(x)
    //
    // Counts elements strictly smaller than x.
    //
    // Return:
    //     number of elements < x
    // -------------------------------------------------------

    int count_less(int x) {

        return t.order_of_key({x, LLONG_MIN});
    }


    // -------------------------------------------------------
    // count_less_equal(x)
    //
    // Counts elements <= x.
    //
    // Return:
    //     number of elements <= x
    // -------------------------------------------------------

    int count_less_equal(int x) {

        return t.order_of_key({x, LLONG_MAX});
    }
};


/*
===========================================================
QUICK REFERENCE
===========================================================

ORDERED SET:

    ordered_set s;

    s.insert(x);
    s.erase(x);
    s.find(x);
    s.lower_bound(x);
    s.upper_bound(x);

    s.find_by_order(k);
        -> kth smallest, 0-based

    s.order_of_key(x);
        -> number of elements < x

    s.size();
    s.empty();
    s.clear();


ORDERED MULTISET:

    ordered_multiset ms;

    ms.insert({x, unique_id});

    ms.erase({x, unique_id});

    ms.find_by_order(k)->first;
        -> kth smallest value

    ms.order_of_key({x, LLONG_MIN});
        -> number of values < x

    ms.order_of_key({x, LLONG_MAX});
        -> number of values <= x

    count(x):
        ms.order_of_key({x, LLONG_MAX})
        - ms.order_of_key({x, LLONG_MIN})


===========================================================
TIME COMPLEXITY
===========================================================

insert()           O(log n)
erase()            O(log n)
find()             O(log n)
lower_bound()      O(log n)
upper_bound()      O(log n)
find_by_order()    O(log n)
order_of_key()     O(log n)
size()             O(1)
empty()            O(1)
clear()            O(n)

===========================================================
*/
