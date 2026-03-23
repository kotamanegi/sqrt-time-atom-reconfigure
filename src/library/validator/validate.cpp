#pragma once

#include "library/validator/simulator.cpp"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/io/analysis.cpp"
#include "library/logger/logger.cpp"

bool validate(ProblemInstance problem, State solution)
{
  logger &log = logger::get_instance();
  Environment source = problem.start;
  Environment final_configuration = simulate(source, solution);

  if (problem.problem_type == ProblemType::GRID_RECONFIGURATION)
  {
    // Grid Reconfiguration Type: form the largest possible defect-free square atom array

    // Calculate the total number of atoms in the source configuration
    int total_atoms = 0;
    for (int r = 0; r < source.h; r++)
    {
      for (int c = 0; c < source.w; c++)
      {
        if (source.grid[r][c] == 1)
        {
          total_atoms++;
        }
      }
    }

    // Calculate the side length L of the target square
    int L = (int)sqrt(total_atoms);

    // Early return if L is 0 (no atoms)
    if (L == 0)
    {
      log.info("Grid reconfiguration validation successful: L=0 (no atoms required)");
      return true;
    }

    // Build 2D prefix sum array for efficient range sum queries
    int h = final_configuration.h;
    int w = final_configuration.w;
    vector<vector<int>> prefix_sum(h + 1, vector<int>(w + 1, 0));

    for (int r = 1; r <= h; r++)
    {
      for (int c = 1; c <= w; c++)
      {
        prefix_sum[r][c] = final_configuration.grid[r - 1][c - 1] +
                           prefix_sum[r - 1][c] +
                           prefix_sum[r][c - 1] -
                           prefix_sum[r - 1][c - 1];
      }
    }

    // Function to get sum of rectangle from (r1,c1) to (r2,c2) inclusive (0-indexed)
    auto get_rectangle_sum = [&](int r1, int c1, int r2, int c2) -> int
    {
      // Convert to 1-indexed for prefix_sum array
      r1++;
      c1++;
      r2++;
      c2++;
      return prefix_sum[r2][c2] - prefix_sum[r1 - 1][c2] - prefix_sum[r2][c1 - 1] + prefix_sum[r1 - 1][c1 - 1];
    };

    // Check if there exists a position (r0, c0) such that
    // final_configuration[r][c] = 1 for all r0 <= r < r0+L and c0 <= c < c0+L
    for (int r0 = 0; r0 <= h - L; r0++)
    {
      for (int c0 = 0; c0 <= w - L; c0++)
      {
        // Use 2D prefix sum to check if the L×L square is defect-free
        // A square is defect-free if the sum equals L*L (all cells are 1)
        int square_sum = get_rectangle_sum(r0, c0, r0 + L - 1, c0 + L - 1);

        if (square_sum == L * L)
        {
          log.info("Grid reconfiguration validation successful: Found " +
                   to_string(L) + "x" + to_string(L) + " defect-free square at (" +
                   to_string(r0) + ", " + to_string(c0) + ")");
          return true;
        }
      }
    }

    log.error("Grid reconfiguration validation failed: No " + to_string(L) + "x" +
              to_string(L) + " defect-free square found");
    log.info(final_configuration);
    return false;
  }
  else if (problem.problem_type == ProblemType::ARBITRARY_RECONFIGURATION || problem.problem_type == ProblemType::PART_RANDOM_ROWWISE_RECONFIGURATION || problem.problem_type == ProblemType::PART_GATHER_ROWWISE_RECONFIGURATION || problem.problem_type == ProblemType::L_RECONFIGURATION)
  {
    // Arbitrary Reconfiguration Type: match the target pattern exactly

    Environment target = problem.target_for_arbitrary_reconfiguration;

    // Check if the dimensions match
    if (final_configuration.h != target.h || final_configuration.w != target.w)
    {
      log.error("Arbitrary reconfiguration validation failed: Dimension mismatch");
      return false;
    }

    // Check if the final configuration matches the target exactly
    for (int r = 0; r < target.h; r++)
    {
      for (int c = 0; c < target.w; c++)
      {
        if (final_configuration.grid[r][c] != target.grid[r][c])
        {
          log.error("Arbitrary reconfiguration validation failed: Mismatch at position (" +
                    to_string(r) + ", " + to_string(c) + ")");
          return false;
        }
      }
    }

    log.info("Arbitrary reconfiguration validation successful: Final configuration matches target");
    return true;
  }
  else
  {
    log.error("Unknown problem type");
    return false;
  }
}
