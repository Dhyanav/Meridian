#pragma once

#include <vector>

namespace meridian {

/// Union-Find (Disjoint Set Union) data structure.
///
/// Implements path-halving compression and union-by-rank.
/// Provides O(α(n)) amortised per-operation complexity.
///
/// Used by Kruskal's MST algorithm and graph connectivity utilities.
/// Not benchmarked directly.
class UnionFind {
public:
    explicit UnionFind(int n);

    /// Find the canonical representative of the set that contains @p x.
    /// Applies path-halving compression in-place.
    [[nodiscard]] int find(int x);

    /// Merge the sets containing @p x and @p y.
    /// @return true  if they were in different sets (a union occurred).
    /// @return false if they were already in the same set (no-op).
    bool unite(int x, int y);

    /// Return true iff @p x and @p y belong to the same set.
    [[nodiscard]] bool connected(int x, int y);

    /// Number of distinct connected components.
    [[nodiscard]] int components() const noexcept;

    /// Size of the set that contains @p x.
    [[nodiscard]] int setSize(int x);

private:
    int              m_n;
    int              m_components;
    std::vector<int> m_parent;
    std::vector<int> m_rank;
    std::vector<int> m_size;
};

} // namespace meridian
