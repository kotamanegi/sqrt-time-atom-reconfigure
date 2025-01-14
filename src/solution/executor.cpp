#pragma once

#include "bits/stdc++.h"
#include "library/config/config.cpp"
#include "library/logger/logger.cpp"
#include "library/io/testcase_seed.cpp"
#include "library/generator/generator.cpp"
#include "library/io/analysis.cpp"
#include "library/validator/validate.cpp"
#include "solution/proposed/proposed_full_solution.cpp"
#include "solution/proposed/proposed_shortcut_solution.cpp"
#include "solution/tetris/tetris_solution.cpp"
#include "solution/origami/origami.cpp"
#include "solution/proposed/proposed_origami_solution.cpp"
#include <chrono>
#include <ctime>

using namespace std;

TestcaseSeed load_seed(logger &log);
std::pair<std::vector<State>, AnalysisInfo> launch_solver(logger &log, ProblemInstances testcases);
std::vector<State> execute_solver(ProblemInstances testcases);

void execute()
{
    logger &log = logger::get_instance();
    Config config = get_config();

    // load testcases
    TestcaseSeed seed = load_seed(log);

    // generate testcases
    log.info("Generating testcases...");
    ProblemInstances testcases = generate_testcase(seed);
    log.info("Generated testcases.");

    // execute testcases
    auto [result, info] = launch_solver(log, testcases);

    // output results
    log.info("Outputting results...");
    if (!config.skip_output_result)
    {
        ofstream ofs(config.result_path);
        ofs << (json)result << endl;
    }
    {
        ofstream ofs = ofstream(config.analysis_path);
        ofs << (json)info << endl;
    }
    log.info("Finished outputting results.");
}

TestcaseSeed load_seed(logger &log)
{
    log.info("Loading testcase seeds...");
    Config config = get_config();
    ifstream ifs(config.testcase_path);
    json j;
    ifs >> j;
    TestcaseSeed seed = j;
    log.info("Loaded testcase seeds.");
    return seed;
}

std::pair<std::vector<State>, AnalysisInfo> launch_solver(logger &log, ProblemInstances testcases)
{
    log.info("Executing testcases...");

    // Start measuring wall time and CPU time
    auto start_wall_time = chrono::high_resolution_clock::now();
    clock_t start_cpu_time = clock();

    // execute algorithm
    std::vector<State> result = execute_solver(testcases);

    // End measuring wall time and CPU time
    auto end_wall_time = chrono::high_resolution_clock::now();
    clock_t end_cpu_time = clock();

    // Calculate elapsed times
    chrono::duration<double> elapsed_wall_time = end_wall_time - start_wall_time;
    double elapsed_cpu_time = double(end_cpu_time - start_cpu_time) / CLOCKS_PER_SEC;

    // validate results
    log.info("Validating results...");
    std::vector<SolutionEvaluationResult> scores;
    try
    {
        scores = validate(testcases, result);
    }
    catch (std::exception &e)
    {
        log.error("Validation was unsuccessful. Exiting...");
        log.error(e.what());
        AnalysisInfo info = {
            false,
            elapsed_wall_time.count(),
            elapsed_cpu_time,
            {}};
        throw e;
    }
    log.info("Validation was successful.");

    log.info("Creating analysis info...");
    AnalysisInfo info = {
        true,
        elapsed_wall_time.count(),
        elapsed_cpu_time,
        scores};

    log.info("Finished executing testcases.");
    return {result, info};
}

std::vector<State> execute_solver(ProblemInstances testcases)
{
    Config config = get_config();
    if (config.algorithm == AlgorithmChoice::PROPOSED_FULL)
    {
        return proposed_full_solution(testcases);
    }
    if (config.algorithm == AlgorithmChoice::PROPOSED_SHORTCUT)
    {
        return proposed_shortcut_solution(testcases);
    }
    if (config.algorithm == AlgorithmChoice::TETRIS)
    {
        return tetris_solution(testcases);
    }
    if (config.algorithm == AlgorithmChoice::ORIGAMI)
    {
        return origami_solution(testcases);
    }
    if (config.algorithm == AlgorithmChoice::PROPOSED_ORIGAMI)
    {
        return proposed_origami_solution(testcases);
    }
    throw runtime_error("Invalid algorithm choice.");
}