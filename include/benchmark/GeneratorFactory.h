#pragma once

#include "core/GraphGenerator.h"

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace meridian {

/// Singleton factory that maps generator name strings to factory functions.
///
/// All five built-in generators are registered in the constructor.
/// Additional generators can be registered at runtime via registerGenerator().
///
/// Pattern: Factory + Singleton (thread-safe under C++11 static init rules).
class GeneratorFactory {
public:
    using Creator = std::function<std::unique_ptr<GraphGenerator>()>;

    static GeneratorFactory& instance();

    void registerGenerator(const std::string& name, Creator creator);

    /// Create a fresh generator instance by name.
    /// Throws std::invalid_argument for unknown names.
    [[nodiscard]] std::unique_ptr<GraphGenerator> create(const std::string& name) const;

    [[nodiscard]] std::vector<std::string> availableGenerators() const;
    [[nodiscard]] bool                     isRegistered(const std::string& name) const;

private:
    GeneratorFactory();
    GeneratorFactory(const GeneratorFactory&)            = delete;
    GeneratorFactory& operator=(const GeneratorFactory&) = delete;

    std::map<std::string, Creator> m_registry;
};

} // namespace meridian
