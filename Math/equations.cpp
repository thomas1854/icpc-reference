/*
    - We need the largest number not exceeding MAX that has the same remainder as S modulo g.
    answer = MAX - ((MAX - S) mod g)

    - The values of (a * K) mod m, for all integers K, are exactly the multiples of gcd(a,m) modulo m.
*/