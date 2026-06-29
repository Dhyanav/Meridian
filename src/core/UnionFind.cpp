#include "core/UnionFind.h"

#include <numeric>
#include <stdexcept>
#include <string>

namespace meridian {

UnionFind::UnionFind(int n)
    : m_n(n)
    , m_components(n)
    , m_parent(static_cast<std::size_t>(n))
    , m_rank(static_cast<std::size_t>(n), 0)
    , m_size(static_cast<std::size_t>(n), 1)
{
    std::iota(m_parent.begin(), m_parent.end(), 0);
}

int UnionFind::find(int x) {
    if (x < 0 || x >= m_n) {
        throw std::out_of_range("UnionFind::find: index " +
                                std::to_string(x) + " out of range");
    }
    // Path-halving: make every other node on the path point to its grandparent.
    while (m_parent[static_cast<std::size_t>(x)] != x) {
        int& px = m_parent[static_cast<std::size_t>(x)];
        px = m_parent[static_cast<std::size_t>(px)];   // grandparent
        x  = px;
    }
    return x;
}

bool UnionFind::unite(int x, int y) {
    int px = find(x);
    int py = find(y);

    if (px == py) return false;   // already in the same set

    // Union by rank: attach shorter tree under taller tree.
    if (m_rank[static_cast<std::size_t>(px)] < m_rank[static_cast<std::size_t>(py)]) {
        std::swap(px, py);
    }
    m_parent[static_cast<std::size_t>(py)] = px;
    m_size[static_cast<std::size_t>(px)]  += m_size[static_cast<std::size_t>(py)];

    if (m_rank[static_cast<std::size_t>(px)] == m_rank[static_cast<std::size_t>(py)]) {
        ++m_rank[static_cast<std::size_t>(px)];
    }

    --m_components;
    return true;
}

bool UnionFind::connected(int x, int y) {
    return find(x) == find(y);
}

int UnionFind::components() const noexcept {
    return m_components;
}

int UnionFind::setSize(int x) {
    return m_size[static_cast<std::size_t>(find(x))];
}

} // namespace meridian
