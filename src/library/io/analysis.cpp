#pragma once

#include "bits/stdc++.h"
#include "nlohmann/json.hpp"
using namespace std;
using json = nlohmann::json;

typedef struct SolutionEvaluationResult {
    bool success;
    int score;
} SolutionEvaluationResult;

typedef struct AnalysisInfo {
    bool success;
    double elapsed_wall_time_seconds;
    double elapsed_cpu_time_seconds;
    std::vector<SolutionEvaluationResult> scores_per_instance;
} AnalysisInfo;

void from_json(const json& j, SolutionEvaluationResult& result) {
    j.at("success").get_to(result.success);
    j.at("score").get_to(result.score);
}

void to_json(json& j, const SolutionEvaluationResult& result) {
    j = json{
        {"success", result.success},
        {"score", result.score}
    };
}

void from_json(const json& j, AnalysisInfo& info) {
    j.at("success").get_to(info.success);
    j.at("elapsed_wall_time_seconds").get_to(info.elapsed_wall_time_seconds);
    j.at("elapsed_cpu_time_seconds").get_to(info.elapsed_cpu_time_seconds);
    j.at("scores_per_instance").get_to(info.scores_per_instance);
}

void to_json(json& j, const AnalysisInfo& info) {
    j = json{
        {"success", info.success},
        {"elapsed_wall_time_seconds", info.elapsed_wall_time_seconds},
        {"elapsed_cpu_time_seconds", info.elapsed_cpu_time_seconds},
        {"scores_per_instance", info.scores_per_instance}
    };
}

