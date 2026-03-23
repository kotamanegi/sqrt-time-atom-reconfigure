import os
from .models import Config, Analysis, ExperimentFile, ExperimentResultRow
import pandas as pd

def load_analysises_rows(path: str) -> pd.DataFrame:
    """指定されたパスから実験結果の行データを読み込む"""
    rows = []
    loaded_count = 0
    for pathname, dirnames, filenames in os.walk(path):
        analysis = None
        config = None
        for filename in filenames:
            if filename not in {"analysis.json", "config.json"}:
                continue
            filepath = os.path.join(pathname, filename)
            if filename == "config.json":
                with open(filepath, "r") as f:
                    config = Config.parse_raw(f.read())
            elif filename == "analysis.json":
                with open(filepath, "r") as f:
                    analysis = Analysis.parse_raw(f.read())
        if analysis and config:
            print(f"Loading analysis from {pathname}")
            print(f"- Probability: {config.testcase.p}")
            for x in analysis.scores_per_instance:
                row = ExperimentResultRow(
                    algorithm=config.algorithm,
                    problem_type=config.testcase.problem_type,
                    problem_size_h=config.testcase.h,
                    problem_size_w=config.testcase.w,
                    problem_p=config.testcase.p,
                    validate_solution=config.validate_solution,
                    elapsed_wall_time_seconds=analysis.elapsed_wall_time_seconds,
                    elapsed_cpu_time_seconds=analysis.elapsed_cpu_time_seconds,
                    is_successful=x.is_successful,
                    number_of_captures=x.number_of_captures,
                    movement_distance_linear=x.movement_distance_linear,
                    movement_distance_squared=x.movement_distance_squared,
                    avg_moved_atoms=x.avg_moved_atoms,
                    avg_moved_distance=x.avg_moved_distance,
                    avg_moved_count_per_atom=x.avg_moved_count_per_atom,
                    is_three_step_strategy_enabled=x.is_three_step_strategy_enabled
                )
                rows.append(row)
            loaded_count += 1
        else:
            print(f"Warning: Missing analysis or config in {pathname}")

    print(f"Loaded {loaded_count} analysis files, {len(rows)} rows.")
    return pd.DataFrame([row.model_dump() for row in rows])

def load_analysises(path: str) -> list[ExperimentFile]:
    """指定されたパスから実験結果を読み込む"""
    analysises = []
    for pathname, dirnames, filenames in os.walk(path):
        analysis = None
        config = None
        for filename in filenames:
            if filename not in {"analysis.json", "config.json"}:
                continue
            filepath = os.path.join(pathname, filename)
            if filename == "config.json":
                with open(filepath, "r") as f:
                    config = Config.parse_raw(f.read())
            elif filename == "analysis.json":
                with open(filepath, "r") as f:
                    analysis = Analysis.parse_raw(f.read())
        if analysis and config:
            analysises.append(ExperimentFile(name=pathname, config=config, analysis=analysis))
    return analysises


def calculate_average_score(experiment: ExperimentFile, score_attr: str) -> float:
    """実験結果から指定された属性の平均スコアを計算する"""
    score = 0
    count = 0
    for single in experiment.analysis.scores_per_instance:
        if not single.is_successful:
            continue
        score += getattr(single, score_attr)
        count += 1
    if count == 0:
        return 0
    return score / count
