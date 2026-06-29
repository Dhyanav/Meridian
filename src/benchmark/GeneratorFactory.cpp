#include "benchmark/GeneratorFactory.h"

#include "generators/CompleteGraph.h"
#include "generators/GridGraph.h"
#include "generators/RandomDAG.h"
#include "generators/RandomGraph.h"
#include "generators/RandomTree.h"

#include <stdexcept>

namespace meridian {

GeneratorFactory& GeneratorFactory::instance() {
    static GeneratorFactory inst;
    return inst;
}

GeneratorFactory::GeneratorFactory() {
    registerGenerator("RandomGraph",   []{ return std::make_unique<RandomGraph>();   });
    registerGenerator("RandomTree",    []{ return std::make_unique<RandomTree>();    });
    registerGenerator("RandomDAG",     []{ return std::make_unique<RandomDAG>();     });
    registerGenerator("GridGraph",     []{ return std::make_unique<GridGraph>();     });
    registerGenerator("CompleteGraph", []{ return std::make_unique<CompleteGraph>(); });
}

void GeneratorFactory::registerGenerator(const std::string& name, Creator creator) {
    m_registry[name] = std::move(creator);
}

std::unique_ptr<GraphGenerator> GeneratorFactory::create(const std::string& name) const {
    const auto it = m_registry.find(name);
    if (it == m_registry.end()) {
        throw std::invalid_argument(
            "GeneratorFactory: unknown generator '" + name +
            "'. Check availableGenerators() for valid names.");
    }
    return it->second();
}

std::vector<std::string> GeneratorFactory::availableGenerators() const {
    std::vector<std::string> names;
    names.reserve(m_registry.size());
    for (const auto& [name, creator] : m_registry) {
        names.push_back(name);
    }
    return names;
}

bool GeneratorFactory::isRegistered(const std::string& name) const {
    return m_registry.count(name) > 0;
}

} // namespace meridian
