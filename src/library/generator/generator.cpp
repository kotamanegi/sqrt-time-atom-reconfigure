#pragma once

#include <bits/stdc++.h>
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/generator/random.cpp"

class ProblemInstanceGenerator
{
private:
    int n;    // Array size (n x n)
    double p; // Filling probability
    ProblemType problem_type;
    Xor128Generator rng;

public:
    ProblemInstanceGenerator(int array_size, double filling_probability, ProblemType type, unsigned int seed_value)
        : n(array_size), p(filling_probability), problem_type(type), rng(seed_value)
    {
    }

    ProblemInstance generate_testcase()
    {
        Environment start;
        start.h = n;
        start.w = n;
        start.grid = vector<vector<int>>(n, vector<int>(n, 0));

        // Generate stochastic initial configuration with filling probability p
        REP(i, n)
        {
            REP(j, n)
            {
                // Generate random value between 0 and 1, fill if < p
                double rand_val = (double)(rng.next() % 10000) / 10000.0;
                start.grid[i][j] = (rand_val < p) ? 1 : 0;
            }
        }

        Environment target_for_arbitrary_reconfiguration;
        target_for_arbitrary_reconfiguration.h = n;
        target_for_arbitrary_reconfiguration.w = n;
        target_for_arbitrary_reconfiguration.grid = vector<vector<int>>(n, vector<int>(n, 0));

        if (problem_type == ProblemType::GRID_RECONFIGURATION)
        {
            generate_grid_target(start, target_for_arbitrary_reconfiguration);
        }
        else if (problem_type == ProblemType::ARBITRARY_RECONFIGURATION)
        {
            generate_arbitrary_target(start, target_for_arbitrary_reconfiguration);
        }
        else if (problem_type == ProblemType::L_RECONFIGURATION)
        {
            generate_L_shaped_target(start, target_for_arbitrary_reconfiguration);
        }
        else if (problem_type == ProblemType::PART_RANDOM_ROWWISE_RECONFIGURATION)
        {
            generate_rowwise_reconfiguration_target(start, target_for_arbitrary_reconfiguration, false);
        }
        else if (problem_type == ProblemType::PART_GATHER_ROWWISE_RECONFIGURATION)
        {
            generate_rowwise_reconfiguration_target(start, target_for_arbitrary_reconfiguration, true);
        }
        else
        {
            throw std::invalid_argument("Invalid problem type specified.");
        }

        ProblemInstance instance;
        instance.start = start;
        instance.target_for_arbitrary_reconfiguration = target_for_arbitrary_reconfiguration;
        instance.problem_type = problem_type;

        return instance;
    }

private:
    void generate_grid_target(const Environment &start, Environment &target)
    {
        // Count total atoms in source configuration
        int total_atoms = 0;
        REP(i, n)
        {
            REP(j, n)
            {
                if (start.grid[i][j] == 1)
                {
                    total_atoms++;
                }
            }
        }

        // Calculate largest possible square grid size L
        int L = (int)sqrt(total_atoms);

        // Place L x L square grid at top-left corner (position (0,0))
        REP(i, L)
        {
            REP(j, L)
            {
                target.grid[i][j] = 1;
            }
        }

        // Verify atom count conservation
        int source_count = 0, target_count = 0;
        REP(i, n)
        {
            REP(j, n)
            {
                source_count += start.grid[i][j];
                target_count += target.grid[i][j];
            }
        }
        assert(target_count <= source_count);
    }

    void generate_arbitrary_target(const Environment &start, Environment &target)
    {
        // Create a list of all grid values (0s and 1s)
        vector<int> grid_values;
        REP(i, n)
        {
            REP(j, n)
            {
                grid_values.push_back(start.grid[i][j]);
            }
        }

        // Shuffle the entire grid values using Fisher-Yates shuffle
        for (int i = grid_values.size() - 1; i > 0; i--)
        {
            int j = rng.next() % (i + 1);
            swap(grid_values[i], grid_values[j]);
        }

        // Place shuffled values back to target grid
        int idx = 0;
        REP(i, n)
        {
            REP(j, n)
            {
                target.grid[i][j] = grid_values[idx++];
            }
        }

        // Verify atom count conservation
        int source_count = 0, target_count = 0;
        REP(i, n)
        {
            REP(j, n)
            {
                source_count += start.grid[i][j];
                target_count += target.grid[i][j];
            }
        }
        assert(source_count == target_count);
    }

    void generate_L_shaped_target(const Environment &start, Environment &target)
    {
        // Count total atoms in source configuration
        int total_atoms = 0;
        REP(i, n)
        {
            REP(j, n)
            {
                if (start.grid[i][j] == 1)
                {
                    total_atoms++;
                }
            }
        }
        for (int t = 0; t < n; ++t)
        {
            for (int i = 0; i < n; ++i)
            {
                if (total_atoms > 0 && target.grid[t][i] == 0)
                {
                    target.grid[t][i] = 1;
                    total_atoms--;
                }
            }
            for (int i = 0; i < n; ++i)
            {
                if (total_atoms > 0 && target.grid[i][t] == 0)
                {
                    target.grid[i][t] = 1;
                    total_atoms--;
                }
            }
        }

        // Verify atom count conservation
        int source_count = 0, target_count = 0;
        REP(i, n)
        {
            REP(j, n)
            {
                source_count += start.grid[i][j];
                target_count += target.grid[i][j];
            }
        }
        assert(source_count == target_count);
    }

    void generate_rowwise_reconfiguration_target(const Environment &start, Environment &target, bool gather)
    {
        // Create target grid by sorting each row of the start grid
        REP(i, n)
        {
            if (gather == false)
            {
                REP(j, n)
                {
                    target.grid[i][j] = start.grid[i][j];
                }
                REP(j, n - 1)
                {
                    int r = rng.next() % (n - 1 - j);
                    swap(target.grid[i][j], target.grid[i][j + r + 1]);
                }
            }
            else
            {
                int counter_atom = 0;
                REP(j, n)
                {
                    counter_atom += start.grid[i][j];
                }
                int l = n / 2 - 1;
                int r = n / 2;
                while (counter_atom > 0)
                {
                    if (l >= 0)
                    {
                        target.grid[i][l] = 1;
                        counter_atom--;
                        l--;
                    }
                    if (counter_atom > 0 && r < n)
                    {
                        target.grid[i][r] = 1;
                        counter_atom--;
                        r++;
                    }
                }
            }
        }

        // Verify atom count conservation
        int source_count = 0, target_count = 0;
        REP(i, n)
        {
            REP(j, n)
            {
                source_count += start.grid[i][j];
                target_count += target.grid[i][j];
            }
            assert(source_count == target_count);
        }
    }
};