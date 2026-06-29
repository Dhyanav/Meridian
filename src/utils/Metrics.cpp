#include "utils/Metrics.h"

#include <iomanip>
#include <sstream>

namespace meridian {

void Metrics::reset() noexcept {
    runtimeMs       = 0.0;
    peakMemoryBytes = 0;
    nodesVisited    = 0;
    edgeRelaxations = 0;
    mstWeight       = 0.0;
    bridgeCount     = 0;
    topoOrderValid  = false;
}

std::string Metrics::csvHeader() {
    return
        "algorithm,"
        "generator,"
        "graph_size,"
        "num_edges,"
        "iteration,"
        "source_vertex,"
        "runtime_ms,"
        "peak_memory_bytes,"
        "nodes_visited,"
        "edge_relaxations,"
        "mst_weight,"
        "bridge_count,"
        "topo_order_valid";
}

std::string Metrics::csvRow() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(6)
        << algorithmName     << ','
        << generatorName     << ','
        << graphSize         << ','
        << numEdges          << ','
        << iteration         << ','
        << sourceVertex      << ','
        << runtimeMs         << ','
        << peakMemoryBytes   << ','
        << nodesVisited      << ','
        << edgeRelaxations   << ','
        << mstWeight         << ','
        << bridgeCount       << ','
        << (topoOrderValid ? 1 : 0);
    return oss.str();
}

} // namespace meridian
