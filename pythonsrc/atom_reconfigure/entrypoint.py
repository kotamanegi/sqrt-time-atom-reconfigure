import typer
import os
from rich import print

from .logic.experiment_runner import build_project, run_experiment, create_configures
from .logic.data_loader import load_analysises
from .logic.graph.figure_creators import (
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
    create_X_atomcount_Y_op_count_loglog_figure
)

app = typer.Typer()

@app.command("build")
def build():
    """プロジェクトをビルドする"""
    build_project()

@app.command("run_experiment")
def run_exp(path: str):
    """指定されたパスの実験を実行する"""
    run_experiment(path)

@app.command("create_configures")
def create_configs(path: str):
    """実験設定ファイルを作成する"""
    create_configures(path)

@app.command("generate_report")
def generate_report(path: str):
    """実験結果からレポートを生成する"""
    print(f"[bold green]Generating report...[/bold green]")
    data = load_analysises(path)
    os.makedirs(os.path.join(path, "figures"), exist_ok=True)
    
    #fig = create_X_testsize_Y_movementdistance_figure(data, problem_type='grid', evaluation_type='linear')
    #fig.savefig(os.path.join(path, "figures/grid_X_testsize_Y_movementdistance_linear.pdf"))
    #fig = create_X_testsize_Y_movementdistance_figure(data, problem_type='arbitrary', evaluation_type='linear')
    #fig.savefig(os.path.join(path, "figures/arbitrary_X_testsize_Y_movementdistance_linear.pdf"))
    #fig = create_X_testsize_Y_movementdistance_figure(data, problem_type='grid', evaluation_type='squared')
    #fig.savefig(os.path.join(path, "figures/grid_X_testsize_Y_movementdistance_squared.pdf"))
    #fig = create_X_testsize_Y_movementdistance_figure(data, problem_type='arbitrary', evaluation_type='squared')
    #fig.savefig(os.path.join(path, "figures/arbitrary_X_testsize_Y_movementdistance_squared.pdf"))

    #fig = create_X_testsize_Y_capturecount_figure(data)
    #fig.savefig(os.path.join(path, "figures/X_testsize_Y_capturecount.pdf"))
    
    #fig = create_X_testsize_Y_failure_rate_figure(data)
    #fig.savefig(os.path.join(path, "figures/X_testsize_Y_failureRate.pdf"))
    
    fig = create_X_atomcount_Y_reconfiguration_time_loglog_figure(data, capture_time=0.035, adjacent_move_time=0.01, problem_type='grid')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_reconfiguration_time_loglog.pdf"))

    fig = create_X_atomcount_Y_travel_distance_loglog_figure(data, problem_type='grid')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_travel_distance_loglog.pdf"))

    fig = create_X_atomcount_Y_op_count_loglog_figure(data, problem_type='grid')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_op_count_loglog.pdf"))

    fig = create_X_atomcount_Y_breakeven_figure(data, evaluation_type='linear')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_breakeven_linear.pdf"))

    fig = create_X_atomcount_Y_breakeven_figure(data, evaluation_type='squared')
    fig.savefig(os.path.join(path, "figures/grid_X_atomcount_Y_breakeven_squared.pdf"))

    fig = create_X_testsize_Y_execution_time_figure(data)
    fig.savefig(os.path.join(path, "figures/X_testsize_Y_executionTime.pdf"))

    


if __name__ == "__main__":
    app()
