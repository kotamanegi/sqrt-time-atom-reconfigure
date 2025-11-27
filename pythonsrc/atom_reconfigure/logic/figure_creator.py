import os
from rich import print

import pandas as pd
from .experiment_runner import build_project, run_experiment, create_configures
from .data_loader import load_analysises, load_analysises_rows
from .graph.figure_creators import (
    create_X_atomcount_Y_avg_moved_distance_figure,
    create_X_testsize_Y_movementdistance_figure,
    create_X_atomcount_Y_movementdistance_figure,
    create_X_atomcount_Y_movementdistance_small_figure,
    create_X_testsize_Y_capturecount_figure,
    create_X_testsize_Y_failure_rate_figure,
    create_X_testsize_Y_execution_time_figure,
    create_X_atomcount_Y_breakeven_figure,
    create_X_atomcount_Y_reconfiguration_time_loglog_figure,
    create_X_atomcount_Y_travel_distance_loglog_figure,
    create_X_atomcount_Y_travel_distance_figure,
    create_X_atomcount_Y_op_count_figure,
    create_X_atomcount_Y_op_count_loglog_figure,
    create_X_atomcount_Y_moved_atoms_figure,
    create_X_atomcount_Y_avg_moved_count_per_atom_figure,
    create_X_atomcount_Y_travel_distance_row_wise_figure,
    create_X_atomcount_Y_success_rate_figure,
    create_X_atomcount_Y_avg_moved_count_per_atom_figure
)

def generate_graphs_2(path: str):
    """実験結果からグラフを生成する（追加版）"""
    print(f"[bold green]Generating additional graphs...[/bold green]")
    data = load_analysises_rows(path)

    
    exit(0)


def generate_graphs(path: str):
    """実験結果からグラフを生成する"""
    generate_graphs_2(path)
    print(f"[bold green]Generating graphs...[/bold green]")
    data = load_analysises(path)
    os.makedirs(os.path.join(path, "figures"), exist_ok=True)

    fig = create_X_atomcount_Y_travel_distance_row_wise_figure(data, problem_type='part_random_rowwise_reconfiguration')
    fig.savefig(os.path.join(path, "figures/part_random_rowwise_reconfiguration_X_atomcount_Y_travel_distance.pdf"))

    fig = create_X_atomcount_Y_success_rate_figure(data, problem_type='grid')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_success_rate.pdf"))

    fig = create_X_atomcount_Y_avg_moved_count_per_atom_figure(data, problem_type='grid')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_avg_moved_count_per_atom.pdf"))

    fig = create_X_atomcount_Y_travel_distance_row_wise_figure(data, problem_type='part_gather_rowwise_reconfiguration')
    fig.savefig(os.path.join(path, "figures/part_gather_rowwise_reconfiguration_X_atomcount_Y_travel_distance.pdf"))

    fig = create_X_atomcount_Y_avg_moved_count_per_atom_figure(data, problem_type='grid')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_avg_moved_count_per_atom.pdf"))

    fig = create_X_atomcount_Y_moved_atoms_figure(data, problem_type='grid')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_moved_atoms.pdf"))

    fig = create_X_atomcount_Y_avg_moved_distance_figure(data, problem_type='grid')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_avg_moved_distance.pdf"))

    fig = create_X_atomcount_Y_reconfiguration_time_loglog_figure(data, capture_time=0.035, adjacent_move_time=0.01, problem_type='grid')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_reconfiguration_time_loglog.pdf"))

    fig = create_X_atomcount_Y_travel_distance_loglog_figure(data, problem_type='grid')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_travel_distance_loglog.pdf"))

    fig = create_X_atomcount_Y_op_count_loglog_figure(data, problem_type='grid')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_op_count_loglog.pdf"))

    fig = create_X_atomcount_Y_breakeven_figure(data, problem_type='grid', evaluation_type='linear')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_breakeven_linear.pdf"))

    fig = create_X_atomcount_Y_breakeven_figure(data, problem_type='grid', evaluation_type='squared')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_breakeven_squared.pdf"))

    fig = create_X_atomcount_Y_reconfiguration_time_loglog_figure(data, capture_time=0.035, adjacent_move_time=0.01, problem_type='arbitrary')
    fig.savefig(os.path.join(path, "figures/arbitrary_X_atomcount_Y_reconfiguration_time_loglog.pdf"))

    fig = create_X_atomcount_Y_travel_distance_loglog_figure(data, problem_type='arbitrary')
    fig.savefig(os.path.join(path, "figures/arbitrary_X_atomcount_Y_travel_distance_loglog.pdf"))

    fig = create_X_atomcount_Y_op_count_loglog_figure(data, problem_type='arbitrary')
    fig.savefig(os.path.join(path, "figures/arbitrary_X_atomcount_Y_op_count_loglog.pdf"))

    fig = create_X_atomcount_Y_breakeven_figure(data, problem_type='arbitrary', evaluation_type='linear')
    fig.savefig(os.path.join(path, "figures/arbitrary_X_atomcount_Y_breakeven_linear.pdf"))

    fig = create_X_atomcount_Y_breakeven_figure(data, problem_type='arbitrary', evaluation_type='squared')
    fig.savefig(os.path.join(path, "figures/arbitrary_X_atomcount_Y_breakeven_squared.pdf"))

    

