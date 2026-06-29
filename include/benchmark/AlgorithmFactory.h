#pragma once

#include "core/GraphAlgorithm.h"

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace meridian {

/// Singleton factory that maps algorithm name strings to factory functions.
///
/// All nine built-in algorithms are registered in the constructor.
/// Additional algorithms can be registered at runtime via registerAlgorithm().
///
/// Pattern: Factory + Singleton (thread-safe under C++11 static init rules).
class AlgorithmFactory {
public:
    using Creator = std::function<std::unique_ptr<GraphAlgorithm>()>;

    static AlgorithmFactory& instance();

    void registerAlgorithm(const std::string& name, Creator creator);

    /// Create a fresh algorithm instance by name.
    /// Throws std::invalid_argument for unknown names.
    [[nodiscard]] std::unique_ptr<GraphAlgorithm> create(const std::string& name) const;

    [[nodiscard]] std::vector<std::string> availableAlgorithms() const;
    [[nodiscard]] bool                     isRegistered(const std::string& name) const;

private:
    AlgorithmFactory();
    AlgorithmFactory(const AlgorithmFactory&)            = delete;
    AlgorithmFactory& operator=(const AlgorithmFactory&) = delete;

    std::map<std::string, Creator> m_registry;
};

} // namespace meridian
