#include "benchmark/AlgorithmFactory.h"

#include "algorithms/BFS.h"
#include "algorithms/BellmanFord.h"
#include "algorithms/DFS.h"
#include "algorithms/DFSTopoSort.h"
#include "algorithms/Dijkstra.h"
#include "algorithms/KahnTopoSort.h"
#include "algorithms/Kruskal.h"
#include "algorithms/Prim.h"
#include "algorithms/TarjanBridges.h"

#include <stdexcept>

namespace meridian {

AlgorithmFactory& AlgorithmFactory::instance() {
    static AlgorithmFactory inst;
    return inst;
}

AlgorithmFactory::AlgorithmFactory() {
    registerAlgorithm("BFS",           []{ return std::make_unique<BFS>();          });
    registerAlgorithm("DFS",           []{ return std::make_unique<DFS>();          });
    registerAlgorithm("Dijkstra",      []{ return std::make_unique<Dijkstra>();     });
    registerAlgorithm("BellmanFord",   []{ return std::make_unique<BellmanFord>();  });
    registerAlgorithm("Prim",          []{ return std::make_unique<Prim>();         });
    registerAlgorithm("Kruskal",       []{ return std::make_unique<Kruskal>();      });
    registerAlgorithm("TarjanBridges", []{ return std::make_unique<TarjanBridges>();});
    registerAlgorithm("DFSTopoSort",   []{ return std::make_unique<DFSTopoSort>(); });
    registerAlgorithm("KahnTopoSort",  []{ return std::make_unique<KahnTopoSort>();});
}

void AlgorithmFactory::registerAlgorithm(const std::string& name, Creator creator) {
    m_registry[name] = std::move(creator);
}

std::unique_ptr<GraphAlgorithm> AlgorithmFactory::create(const std::string& name) const {
    const auto it = m_registry.find(name);
    if (it == m_registry.end()) {
        throw std::invalid_argument(
            "AlgorithmFactory: unknown algorithm '" + name +
            "'. Check availableAlgorithms() for valid names.");
    }
    return it->second();
}

std::vector<std::string> AlgorithmFactory::availableAlgorithms() const {
    std::vector<std::string> names;
    names.reserve(m_registry.size());
    for (const auto& [name, creator] : m_registry) {
        names.push_back(name);
    }
    return names;
}

bool AlgorithmFactory::isRegistered(const std::string& name) const {
    return m_registry.count(name) > 0;
}

} // namespace meridian
