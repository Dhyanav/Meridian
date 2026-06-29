#include "benchmark/BenchmarkRunner.h"

#include <sstream>
#include <stdexcept>
#include <string>

// Platform memory sampling (POSIX only; falls back to 0 on unsupported platforms)
#if defined(__linux__) || defined(__APPLE__) || defined(__unix__)
#  include <sys/resource.h>
static std::size_t rssBytes() noexcept {
    struct rusage ru{};
    if (::getrusage(RUSAGE_SELF, &ru) != 0) return 0;
#  ifdef __APPLE__
    return static_cast<std::size_t>(ru.ru_maxrss);           // macOS: bytes
#  else
    return static_cast<std::size_t>(ru.ru_maxrss) * 1024UL;  // Linux: kibibytes → bytes
#  endif
}
#else
static std::size_t rssBytes() noexcept { return 0; }
#endif

namespace meridian {

// ── Construction ──────────────────────────────────────────────────────────

BenchmarkRunner::BenchmarkRunner(const BenchmarkConfig& config)
    : m_config(config)
    , m_exporter(config.outputDir)
{}

// ── Public API ────────────────────────────────────────────────────────────

void BenchmarkRunner::run() {
    LOG_INFO("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
    LOG_INFO("Meridian BenchmarkRunner — starting suite");
    LOG_INFO("Generator : " + m_config.generator);
    LOG_INFO("Vertices  : " + std::to_string(m_config.generatorConfig.numVertices));
    LOG_INFO("Algorithms: " + std::to_string(m_config.algorithms.size()));
    LOG_INFO("Iterations: " + std::to_string(m_config.iterations));
    LOG_INFO("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");

    // ── Generate graph ────────────────────────────────────────────────────
    auto& genFactory = GeneratorFactory::instance();
    if (!genFactory.isRegistered(m_config.generator)) {
        throw std::invalid_argument(
            "BenchmarkRunner: unknown generator '" + m_config.generator + "'");
    }

    auto generator = genFactory.create(m_config.generator);
    LOG_INFO("Generating graph...");
    const Graph graph = generator->generate(m_config.generatorConfig);

    LOG_INFO("Graph ready — V=" + std::to_string(graph.numVertices()) +
             "  E=" + std::to_string(graph.numEdges()) +
             "  directed=" + (graph.isDirected() ? "yes" : "no") +
             "  weighted=" + (graph.isWeighted() ? "yes" : "no"));

    // ── Run each algorithm × iterations ───────────────────────────────────
    auto& algoFactory = AlgorithmFactory::instance();

    for (const auto& algoName : m_config.algorithms) {
        if (!algoFactory.isRegistered(algoName)) {
            LOG_WARN("Unknown algorithm '" + algoName + "' — skipping.");
            continue;
        }

        LOG_INFO("── " + algoName + " ──────────────────────────────────────");

        for (int iter = 1; iter <= m_config.iterations; ++iter) {
            runSingleIteration(graph, algoName, iter);
        }
    }

    // ── Export ────────────────────────────────────────────────────────────
    LOG_INFO("Exporting results → " + m_config.outputDir);
    m_exporter.exportAll(m_config.csvFilename, m_config.jsonFilename);

    LOG_INFO("CSV  : " + m_config.outputDir + "/" + m_config.csvFilename);
    LOG_INFO("JSON : " + m_config.outputDir + "/" + m_config.jsonFilename);
    LOG_INFO("Visualise: python3 scripts/plot_results.py " +
             m_config.outputDir + "/" + m_config.csvFilename);
    LOG_INFO("Done.");
}

const ResultExporter& BenchmarkRunner::exporter() const noexcept {
    return m_exporter;
}

// ── Private ───────────────────────────────────────────────────────────────

void BenchmarkRunner::runSingleIteration(const Graph&       graph,
                                          const std::string& algorithmName,
                                          int                iteration) {
    auto algorithm = AlgorithmFactory::instance().create(algorithmName);

    Metrics metrics;
    metrics.algorithmName = algorithmName;
    metrics.generatorName = m_config.generator;
    metrics.graphSize     = graph.numVertices();
    metrics.numEdges      = graph.numEdges();
    metrics.iteration     = iteration;
    metrics.sourceVertex  = m_config.sourceVertex;

    const std::size_t memBefore = rssBytes();
    const AlgorithmResult result =
        algorithm->run(graph, m_config.sourceVertex, metrics);
    const std::size_t memAfter = rssBytes();

    // Record memory delta (clamped to 0 if sampler wraps or shrinks).
    metrics.peakMemoryBytes =
        (memAfter >= memBefore) ? (memAfter - memBefore) : 0;

    if (m_config.verbose) {
        std::ostringstream oss;
        oss << "  iter=" << iteration
            << "  runtime=" << metrics.runtimeMs      << " ms"
            << "  nodes="   << metrics.nodesVisited
            << "  relax="   << metrics.edgeRelaxations;
        if (!result.valid) {
            oss << "  [WARN: " << result.errorMessage << "]";
        }
        LOG_INFO(oss.str());
    }

    m_exporter.addResult(metrics);
}

} // namespace meridian
