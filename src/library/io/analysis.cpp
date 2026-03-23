#pragma once

#include "bits/stdc++.h"
#include "nlohmann/json.hpp"
using namespace std;
using json = nlohmann::json;

typedef struct SolutionEvaluationResult
{
    bool is_successful;
    bool is_three_step_strategy_enabled;
    int number_of_captures;
    int movement_distance_linear;
    double movement_distance_squared;
    double avg_moved_atoms;
    double avg_moved_distance;
    double avg_moved_count_per_atom;
} SolutionEvaluationResult;

typedef struct AnalysisInfo
{
    bool success;
    double elapsed_wall_time_seconds;
    double elapsed_cpu_time_seconds;
    std::vector<SolutionEvaluationResult> scores_per_instance;
} AnalysisInfo;

void from_json(const json &j, SolutionEvaluationResult &result)
{
    j.at("is_successful").get_to(result.is_successful);
    j.at("is_three_step_strategy_enabled").get_to(result.is_three_step_strategy_enabled);
    j.at("number_of_captures").get_to(result.number_of_captures);
    j.at("movement_distance_linear").get_to(result.movement_distance_linear);
    j.at("movement_distance_squared").get_to(result.movement_distance_squared);
    j.at("avg_moved_atoms").get_to(result.avg_moved_atoms);
    j.at("avg_moved_distance").get_to(result.avg_moved_distance);
    j.at("avg_moved_count_per_atom").get_to(result.avg_moved_count_per_atom);
}

void to_json(json &j, const SolutionEvaluationResult &result)
{
    j = json{
        {"is_successful", result.is_successful},
        {"is_three_step_strategy_enabled", result.is_three_step_strategy_enabled},
        {"movement_distance_linear", result.movement_distance_linear},
        {"movement_distance_squared", result.movement_distance_squared},
        {"number_of_captures", result.number_of_captures},
        {"avg_moved_atoms", result.avg_moved_atoms},
        {"avg_moved_distance", result.avg_moved_distance},
        {"avg_moved_count_per_atom", result.avg_moved_count_per_atom}};
}

void from_json(const json &j, AnalysisInfo &info)
{
    j.at("success").get_to(info.success);
    j.at("elapsed_wall_time_seconds").get_to(info.elapsed_wall_time_seconds);
    j.at("elapsed_cpu_time_seconds").get_to(info.elapsed_cpu_time_seconds);
    j.at("scores_per_instance").get_to(info.scores_per_instance);
}

void to_json(json &j, const AnalysisInfo &info)
{
    j = json{
        {"success", info.success},
        {"elapsed_wall_time_seconds", info.elapsed_wall_time_seconds},
        {"elapsed_cpu_time_seconds", info.elapsed_cpu_time_seconds},
        {"scores_per_instance", info.scores_per_instance}};
}
