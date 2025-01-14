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
    PROPOSED_FULL,
    PROPOSED_SHORTCUT,
    TETRIS,
    ORIGAMI,
    PROPOSED_ORIGAMI
};

// map TaskState values to JSON as strings
NLOHMANN_JSON_SERIALIZE_ENUM(AlgorithmChoice, {{INVALID, nullptr},
                                               {PROPOSED_FULL, "proposed_full"},
                                               {PROPOSED_SHORTCUT, "proposed_shortcut"},
                                               {TETRIS, "tetris"},
                                               {ORIGAMI, "origami"},
                                               {PROPOSED_ORIGAMI, "proposed_origami"}});

typedef struct Config
{
    std::string log_path;
    std::string testcase_path;
    std::string result_path;
    std::string analysis_path;
    bool skip_output_result;
    AlgorithmChoice algorithm;
} Config;

void from_json(const json &j, Config &c)
{
    j.at("log_path").get_to(c.log_path);
    j.at("testcase_path").get_to(c.testcase_path);
    j.at("result_path").get_to(c.result_path);
    j.at("analysis_path").get_to(c.analysis_path);
    j.at("skip_output_result").get_to(c.skip_output_result);
    j.at("algorithm").get_to(c.algorithm);
}
void to_json(json &j, const Config &c)
{
    j = json{{"log_path", c.log_path},
             {"testcase_path", c.testcase_path},
             {"result_path", c.result_path},
             {"analysis_path", c.analysis_path},
             {"skip_output_result", c.skip_output_result},
             {"algorithm", c.algorithm}};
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