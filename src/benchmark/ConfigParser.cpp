#include "benchmark/ConfigParser.h"

#include <fstream>
#include <stdexcept>

namespace meridian {

BenchmarkConfig ConfigParser::parseFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error(
            "ConfigParser: cannot open config file '" + path + "'");
    }

    nlohmann::json j;
    try {
        file >> j;
    } catch (const nlohmann::json::parse_error& e) {
        throw std::runtime_error(
            "ConfigParser: JSON parse error in '" + path + "': " +
            std::string(e.what()));
    }

    return parseJson(j);
}

BenchmarkConfig ConfigParser::parseJson(const nlohmann::json& j) {
    BenchmarkConfig cfg;

    // ── Generator ─────────────────────────────────────────────────────────
    if (j.contains("generator")) {
        cfg.generator = j.at("generator").get<std::string>();
    }

    if (j.contains("graph")) {
        cfg.generatorConfig = parseGeneratorConfig(j.at("graph"));
    }

    // ── Algorithms ────────────────────────────────────────────────────────
    if (j.contains("algorithms")) {
        cfg.algorithms = j.at("algorithms").get<std::vector<std::string>>();
    }

    // ── Run control ───────────────────────────────────────────────────────
    if (j.contains("iterations"))    cfg.iterations    = j.at("iterations").get<int>();
    if (j.contains("source_vertex")) cfg.sourceVertex  = j.at("source_vertex").get<int>();
    if (j.contains("verbose"))       cfg.verbose       = j.at("verbose").get<bool>();

    // ── Output paths ──────────────────────────────────────────────────────
    if (j.contains("output")) {
        const auto& out = j.at("output");
        if (out.contains("dir"))  cfg.outputDir    = out.at("dir").get<std::string>();
        if (out.contains("csv"))  cfg.csvFilename  = out.at("csv").get<std::string>();
        if (out.contains("json")) cfg.jsonFilename = out.at("json").get<std::string>();
    }

    return cfg;
}

GeneratorConfig ConfigParser::parseGeneratorConfig(const nlohmann::json& j) {
    GeneratorConfig gc;

    if (j.contains("num_vertices")) gc.numVertices = j.at("num_vertices").get<int>();
    if (j.contains("probability"))  gc.probability = j.at("probability").get<double>();
    if (j.contains("directed"))     gc.directed    = j.at("directed").get<bool>();
    if (j.contains("weighted"))     gc.weighted    = j.at("weighted").get<bool>();
    if (j.contains("min_weight"))   gc.minWeight   = j.at("min_weight").get<double>();
    if (j.contains("max_weight"))   gc.maxWeight   = j.at("max_weight").get<double>();
    if (j.contains("seed"))         gc.seed        = j.at("seed").get<int>();
    if (j.contains("rows"))         gc.rows        = j.at("rows").get<int>();
    if (j.contains("cols"))         gc.cols        = j.at("cols").get<int>();

    return gc;
}

} // namespace meridian
