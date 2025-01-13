#pragma once

#include "library/validator/simulator.cpp"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"

SolutionEvaluationResult validate_single(Environment input, State move, Environment target);

std::vector<SolutionEvaluationResult> validate(ProblemInstances problems, std::vector<State> solutions)
{
  logger &log = logger::get_instance();
  std::vector<SolutionEvaluationResult> results;
  std::vector<std::exception> exceptions;
  for (int i = 0; i < problems.instances.size(); ++i)
  {
    Environment input = problems.instances[i].start;
    Environment target = problems.instances[i].target;
    State solution = solutions[i];
    try
    {
      SolutionEvaluationResult result = validate_single(input, solution, target);
      results.push_back(result);
    }
    catch (std::exception &e)
    {
      log.error("Failed to validate solution");
      log.error(e.what());
      exceptions.push_back(e);
    }
  }
  if (exceptions.size() > 0)
  {
    throw exceptions;
  }
  return results;
}

SolutionEvaluationResult validate_single(Environment input, State move, Environment target)
{
  logger &log = logger::get_instance();

  if (input.h != target.h || input.w != target.w)
  {
    log.error("Invalid target environment size");
    throw std::runtime_error("Invalid target environment size");
  }
  if (input.grid.size() != input.h)
  {
    log.error("Invalid h");
    throw std::runtime_error("Invalid h");
  }
  if (input.grid[0].size() != input.w)
  {
    log.error("Invalid w");
    throw std::runtime_error("Invalid w");
  }
  if (target.grid.size() != target.h)
  {
    log.error("Invalid h");
    throw std::runtime_error("Invalid h");
  }
  if (target.grid[0].size() != target.w)
  {
    log.error("Invalid w");
    throw std::runtime_error("Invalid w");
  }

  if (!move.isValidSolution)
  {
    return SolutionEvaluationResult{false, -1};
  }
  Environment simulated = simulate(input, move);
  for (int i = 0; i < input.h; ++i)
  {
    for (int j = 0; j < input.w; ++j)
    {
      if (target.grid[i][j] == 1 && simulated.grid[i][j] == 0)
      {
        log.error("pos (" + to_string(i) + ", " + to_string(j) + ") is not filled");
        throw std::runtime_error("pos (" + to_string(i) + ", " + to_string(j) + ") is not filled");
      }
    }
  }
  int movement_distance = 0;
  for (int i = 0; i < (int)move.placement.size(); ++i)
  {
    int max_dist[2] = {0, 0};
    for (int j = 0; j < (int)move.placement[i].old_row.size(); ++j)
    {
      int dist = abs(move.placement[i].old_row[j] - move.placement[i].new_row[j]);
      max_dist[0] = std::max(max_dist[0], dist);
    }
    for (int j = 0; j < (int)move.placement[i].old_col.size(); ++j)
    {
      int dist = abs(move.placement[i].old_col[j] - move.placement[i].new_col[j]);
      max_dist[1] = std::max(max_dist[1], dist);
    }
    movement_distance += max_dist[0] + max_dist[1];
  }
  return SolutionEvaluationResult{
      true,
      (int)move.placement.size(),
      movement_distance};
}