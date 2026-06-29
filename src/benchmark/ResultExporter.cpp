#include "benchmark/ResultExporter.h"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <map>
#include <numeric>
#include <stdexcept>

namespace meridian {

namespace fs = std::filesystem;

// ── Construction ──────────────────────────────────────────────────────────

ResultExporter::ResultExporter(const std::string& outputDir)
    : m_outputDir(outputDir)
{}

// ── Public API ────────────────────────────────────────────────────────────

void ResultExporter::addResult(const Metrics& metrics) {
    m_results.push_back(metrics);
}

void ResultExporter::exportCSV(const std::string& filename) const {
    ensureOutputDir();
    const std::string path = m_outputDir + "/" + filename;
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error(
            "ResultExporter: cannot open CSV file '" + path + "'");
    }

    out << Metrics::csvHeader() << '\n';
    for (const auto& m : m_results) {
        out << m.csvRow() << '\n';
    }
}

void ResultExporter::exportJSON(const std::string& filename) const {
    ensureOutputDir();
    const std::string path = m_outputDir + "/" + filename;
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error(
            "ResultExporter: cannot open JSON file '" + path + "'");
    }

    // Build summary in a local nlohmann::json (dependency not leaked to header)
    nlohmann::json j;
    j["total_runs"] = m_results.size();
    j["algorithms"] = nlohmann::json::object();

    // Group by algorithm name
    std::map<std::string, std::vector<const Metrics*>> byAlgo;
    for (const auto& m : m_results) {
        byAlgo[m.algorithmName].push_back(&m);
    }

    for (const auto& [algo, vec] : byAlgo) {
        std::vector<double> runtimes;
        std::vector<double> nodes;
        std::vector<double> relaxations;

        runtimes.reserve(vec.size());
        nodes.reserve(vec.size());
        relaxations.reserve(vec.size());

        for (const auto* mp : vec) {
            runtimes.push_back(mp->runtimeMs);
            nodes.push_back(static_cast<double>(mp->nodesVisited));
            relaxations.push_back(static_cast<double>(mp->edgeRelaxations));
        }

        auto mean = [](const std::vector<double>& v) -> double {
            if (v.empty()) return 0.0;
            return std::accumulate(v.begin(), v.end(), 0.0) /
                   static_cast<double>(v.size());
        };
        auto vmin = [](const std::vector<double>& v) -> double {
            return *std::min_element(v.begin(), v.end());
        };
        auto vmax = [](const std::vector<double>& v) -> double {
            return *std::max_element(v.begin(), v.end());
        };
        auto stddev = [&mean](const std::vector<double>& v) -> double {
            if (v.size() < 2) return 0.0;
            const double m = mean(v);
            double sq = 0.0;
            for (double x : v) sq += (x - m) * (x - m);
            return std::sqrt(sq / static_cast<double>(v.size() - 1));
        };

        nlohmann::json algoJ;
        algoJ["runs"]                         = vec.size();
        algoJ["generator"]                    = vec.front()->generatorName;
        algoJ["graph_size"]                   = vec.front()->graphSize;
        algoJ["runtime_ms"]["mean"]           = mean(runtimes);
        algoJ["runtime_ms"]["std"]            = stddev(runtimes);
        algoJ["runtime_ms"]["min"]            = vmin(runtimes);
        algoJ["runtime_ms"]["max"]            = vmax(runtimes);
        algoJ["nodes_visited"]["mean"]        = mean(nodes);
        algoJ["edge_relaxations"]["mean"]     = mean(relaxations);

        // Optional MST / bridge fields
        double totalMSTWeight  = 0.0;
        double totalBridges    = 0.0;
        bool   hasTopoValid    = false;
        for (const auto* mp : vec) {
            totalMSTWeight += mp->mstWeight;
            totalBridges   += static_cast<double>(mp->bridgeCount);
            if (mp->topoOrderValid) hasTopoValid = true;
        }
        if (totalMSTWeight > 0.0)
            algoJ["mst_weight_mean"] = totalMSTWeight / static_cast<double>(vec.size());
        if (totalBridges > 0.0)
            algoJ["bridge_count_mean"] = totalBridges / static_cast<double>(vec.size());
        if (hasTopoValid)
            algoJ["topo_order_valid"] = true;

        j["algorithms"][algo] = algoJ;
    }

    out << std::setw(4) << j << '\n';
}

void ResultExporter::exportAll(const std::string& csvFile,
                               const std::string& jsonFile) const {
    exportCSV(csvFile);
    exportJSON(jsonFile);
}

const std::vector<Metrics>& ResultExporter::results() const noexcept {
    return m_results;
}

// ── Private ───────────────────────────────────────────────────────────────

void ResultExporter::ensureOutputDir() const {
    if (!m_outputDir.empty()) {
        fs::create_directories(m_outputDir);
    }
}

} // namespace meridian
