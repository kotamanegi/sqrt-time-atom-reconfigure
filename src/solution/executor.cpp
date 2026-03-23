#pragma once

#include "bits/stdc++.h"
#include "library/config/config.cpp"
#include "library/logger/logger.cpp"
#include "library/generator/generator.cpp"
#include "library/io/analysis.cpp"
#include "library/validator/validate.cpp"
#include "library/validator/evaluator.cpp"
#include "solution/tetris/original_tetris_rearrange.cpp"
#include "solution/tetris/arbitrary_refined_tetris.cpp"
#include "solution/proposed/problem_solving/grid_reconfiguration.cpp"
#include "solution/hungarian/hungarian.cpp"
#include <chrono>
#include <ctime>

using namespace std;

AnalysisInfo launch_solver(logger &log, ProblemInstanceGenerator &generator);
State execute_solver(Config &config, ProblemInstance testcase);

void execute()
{
    logger &log = logger::get_instance();
    Config config = get_config();

    // generate testcases
    log.info("Initializing ProblemInstanceGenerator...");
    ProblemInstanceGenerator generator(config.testcase.h, config.testcase.p, config.testcase.problem_type, config.testcase.seed);
    log.info("Initialized ProblemInstanceGenerator.");

    // execute testcases
    auto info = launch_solver(log, generator);

    // output analysis
    log.info("Outputting analysis...");
    {
        ofstream ofs = ofstream(config.analysis_path);
        ofs << (json)info << endl;
    }
    log.info("Finished outputting analysis.");
}

AnalysisInfo launch_solver(logger &log, ProblemInstanceGenerator &generator)
{
    log.info("Executing testcases...");

    // Start measuring wall time and CPU time
    Config config = get_config();
    vector<double> elapsed_wall_times;
    vector<double> elapsed_cpu_times;
    std::vector<SolutionEvaluationResult> evaluation_results;

    for (int i = 0; i < config.testcase.number_of_testcases; i++)
    {
        ProblemInstance testcase = generator.generate_testcase();

        // start measuring wall time and CPU time
        auto start_wall_time = chrono::high_resolution_clock::now();
        clock_t start_cpu_time = clock();

        // Run the solver
        auto result = execute_solver(config, testcase);

        // End measuring wall time and CPU time
        auto end_wall_time = chrono::high_resolution_clock::now();
        clock_t end_cpu_time = clock();

        try
        {
            auto evaluation_result = evaluate(result, testcase.start);
            if (config.validate_solution && evaluation_result.is_successful == true)
            {
                bool isOk = validate(testcase, result);
                if (isOk == false)
                {
                    throw runtime_error("Validation failed for testcase " + to_string(i));
                }
            }
            evaluation_results.push_back(evaluation_result);
        }
        catch (std::exception &e)
        {
            log.error("Validation was unsuccessful. Exiting...");
            log.error(e.what());
            throw e;
        }

        chrono::duration<double> elapsed_wall_time = end_wall_time - start_wall_time;
        double elapsed_cpu_time = double(end_cpu_time - start_cpu_time) / CLOCKS_PER_SEC;

        elapsed_wall_times.push_back(elapsed_wall_time.count());
        elapsed_cpu_times.push_back(elapsed_cpu_time);
    }

    log.info("Creating analysis info...");
    double total_wall_time = accumulate(elapsed_wall_times.begin(), elapsed_wall_times.end(), 0.0);
    double total_cpu_time = accumulate(elapsed_cpu_times.begin(), elapsed_cpu_times.end(), 0.0);
    AnalysisInfo info = {
        true,
        total_wall_time / config.testcase.number_of_testcases,
        total_cpu_time / config.testcase.number_of_testcases,
        evaluation_results};

    log.info("Finished executing testcases.");
    return info;
}

State execute_solver(Config &config, ProblemInstance testcase)
{
    if (config.algorithm == AlgorithmChoice::GRID_TETRIS)
    {
        return tetris_solution(testcase);
    }
    if (config.algorithm == AlgorithmChoice::ARBITRARY_TETRIS)
    {
        return arbitrary_tetris_solution(testcase);
    }
    if (config.algorithm == AlgorithmChoice::PROPOSED_GRID_RECONFIGURATION)
    {
        return GridReconfiguration(testcase.start.grid, true);
    }
    if (config.algorithm == AlgorithmChoice::PROPOSED_ARBITRARY_RECONFIGURATION)
    {
        if (testcase.problem_type == ProblemType::GRID_RECONFIGURATION)
        {
            return GridReconfigurationBasedOnArbitraryReconfiguration(testcase.start.grid);
        }
        else
        {
            return HybridArbitraryReconfiguration(testcase.start.grid, testcase.target_for_arbitrary_reconfiguration.grid);
        }
    }
    if (config.algorithm == AlgorithmChoice::PROPOSED_GRID_WITHOUT_PEEPHOLE_RECONFIGURATION)
    {
        return GridReconfiguration(testcase.start.grid, false);
    }
    if (config.algorithm == AlgorithmChoice::PROPOSED_PART_ROWWISE_ONLY)
    {
        return PartRowWiseReconfiguration(testcase.start.grid, testcase.target_for_arbitrary_reconfiguration.grid);
    }
    if (config.algorithm == AlgorithmChoice::TETRIS_ROWWISE_ONLY)
    {
        logger &log = logger::get_instance();
        log.info("Executing solver...");
        State hoge = row_by_row_rearrange(testcase.start, testcase.target_for_arbitrary_reconfiguration);
        hoge.grid = testcase.target_for_arbitrary_reconfiguration.grid;
        return hoge;
    }
    if (config.algorithm == AlgorithmChoice::HUNGARIAN)
    {
        return hungarian_solution(testcase);
    }
    throw runtime_error("Invalid algorithm choice.");
}