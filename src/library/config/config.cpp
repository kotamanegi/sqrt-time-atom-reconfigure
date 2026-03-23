#pragma once

#include <iostream>
#include <fstream>
#include <ostream>
#include <string>

#include "nlohmann/json.hpp"
using json = nlohmann::json;

bool isInitialized = false;

enum AlgorithmChoice
{
    INVALID,
    GRID_TETRIS,
    ARBITRARY_TETRIS,
    PROPOSED_ARBITRARY_RECONFIGURATION,
    PROPOSED_GRID_RECONFIGURATION,
    PROPOSED_GRID_WITHOUT_PEEPHOLE_RECONFIGURATION,
    PROPOSED_PART_ROWWISE_ONLY,
    TETRIS_ROWWISE_ONLY,
    HUNGARIAN
};

// map TaskState values to JSON as strings
NLOHMANN_JSON_SERIALIZE_ENUM(AlgorithmChoice, {{INVALID, nullptr},
                                               {GRID_TETRIS, "grid_tetris"},
                                               {ARBITRARY_TETRIS, "arbitrary_tetris"},
                                               {PROPOSED_ARBITRARY_RECONFIGURATION, "proposed_arbitrary_reconfiguration"},
                                               {PROPOSED_GRID_RECONFIGURATION, "proposed_grid_reconfiguration"},
                                               {PROPOSED_GRID_WITHOUT_PEEPHOLE_RECONFIGURATION, "proposed_grid_without_peephole_reconfiguration"},
                                               {PROPOSED_PART_ROWWISE_ONLY, "proposed_part_rowwise_only"},
                                               {TETRIS_ROWWISE_ONLY, "tetris_rowwise_only"},
                                               {HUNGARIAN, "hungarian"}});

enum ProblemType
{
    INVALID_PROBLEM,
    ARBITRARY_RECONFIGURATION,
    GRID_RECONFIGURATION,
    L_RECONFIGURATION,
    PART_RANDOM_ROWWISE_RECONFIGURATION,
    PART_GATHER_ROWWISE_RECONFIGURATION
};

NLOHMANN_JSON_SERIALIZE_ENUM(ProblemType, {{INVALID_PROBLEM, nullptr},
                                           {ARBITRARY_RECONFIGURATION, "arbitrary_reconfiguration"},
                                           {GRID_RECONFIGURATION, "grid_reconfiguration"},
                                           {L_RECONFIGURATION, "l_reconfiguration"},
                                           {PART_RANDOM_ROWWISE_RECONFIGURATION, "part_random_rowwise_reconfiguration"},
                                           {PART_GATHER_ROWWISE_RECONFIGURATION, "part_gather_rowwise_reconfiguration"}});
typedef struct TestcaseGenerationSeed
{
    int h;
    int w;
    double p;
    int seed;
    int number_of_testcases;
    ProblemType problem_type = ProblemType::INVALID_PROBLEM; // default to INVALID_PROBLEM
} TestcaseGenerationSeed;

void to_json(json &j, const TestcaseGenerationSeed &t)
{
    j = json{{"h", t.h}, {"w", t.w}, {"p", t.p}, {"number_of_testcases", t.number_of_testcases}, {"seed", t.seed}, {"problem_type", t.problem_type}};
}
void from_json(const json &j, TestcaseGenerationSeed &t)
{
    j.at("h").get_to(t.h);
    j.at("w").get_to(t.w);
    j.at("p").get_to(t.p);
    j.at("number_of_testcases").get_to(t.number_of_testcases);
    j.at("seed").get_to(t.seed);
    j.at("problem_type").get_to(t.problem_type);
}

typedef struct Config
{
    std::string log_path;
    std::string analysis_path;
    TestcaseGenerationSeed testcase;
    AlgorithmChoice algorithm;
    bool validate_solution = true; // whether to validate the solution
} Config;

void from_json(const json &j, Config &c)
{
    j.at("log_path").get_to(c.log_path);
    j.at("testcase").get_to(c.testcase);
    j.at("analysis_path").get_to(c.analysis_path);
    j.at("algorithm").get_to(c.algorithm);
    j.at("validate_solution").get_to(c.validate_solution);
}
void to_json(json &j, const Config &c)
{
    j = json{{"log_path", c.log_path},
             {"testcase", c.testcase},
             {"analysis_path", c.analysis_path},
             {"algorithm", c.algorithm},
             {"validate_solution", c.validate_solution}};
}

Config _config;
void initialize_config(std::string path)
{
    if (isInitialized == true)
    {
        throw std::runtime_error("Config is already initialized.");
    }
    std::ifstream ifs(path);
    json j;
    ifs >> j;
    _config = j;
    isInitialized = true;
}

Config get_config()
{
    if (isInitialized == false)
    {
        throw std::runtime_error("Config is not initialized.");
    }
    return _config;
}