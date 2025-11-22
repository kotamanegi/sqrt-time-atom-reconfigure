"""実験データからプロット用データを抽出する関数群"""

from typing import Callable, Optional
from ..models import ExperimentFile
from ..data_loader import calculate_average_score


def extract_data_points(data: list[ExperimentFile], algorithm: str, 
                       score_type: str, x_transform: Optional[Callable] = None, problem_type: Optional[str] = None) -> tuple[list, list]:
    """実験データからプロット用のデータポイントを抽出"""
    testcase_size_to_score = []
    for exp in data:
        if exp.config.algorithm != algorithm:
            continue
        if problem_type != None and exp.config.testcase.problem_type != problem_type:
            continue
        score = calculate_average_score(exp, score_type)
        if score == 0:
            continue
        x_val = exp.config.testcase.h
        if x_transform:
            x_val = x_transform(x_val)
        testcase_size_to_score.append((x_val, score))
    
    testcase_size_to_score.sort(key=lambda x: x[0])
    X = [x[0] for x in testcase_size_to_score]
    Y = [x[1] for x in testcase_size_to_score]
    return X, Y


def extract_success_rate_data_points(data: list[ExperimentFile], algorithm: str, problem_type: Optional[str] = None) -> tuple[list, list]:
    """成功率データを抽出する専用関数"""
    testcase_size_to_score = []
    for exp in data:
        if exp.config.algorithm != algorithm:
            continue
        if problem_type != None and exp.config.testcase.problem_type != problem_type:
            continue
        score = 0
        count = 0
        for single in exp.analysis.scores_per_instance:
            count += 1
            if single.is_successful:
                score += 1
        if count == 0:
            continue
        score /= count
        testcase_size_to_score.append((exp.config.testcase.h, score))
    
    testcase_size_to_score.sort(key=lambda x: x[0])
    X = [x[0] for x in testcase_size_to_score]
    Y = [x[1] for x in testcase_size_to_score]
    return X, Y


def extract_execution_time_data_points(data: list[ExperimentFile], algorithm: str) -> tuple[list, list]:
    """実行時間データを抽出する専用関数"""
    testcase_size_to_score = []
    for exp in data:
        if exp.config.algorithm != algorithm:
            continue
        if len(exp.analysis.scores_per_instance) == 0:
            continue
        testcase_size = exp.config.testcase.h
        testcase_size_to_score.append(
            (testcase_size, exp.analysis.elapsed_wall_time_seconds)
        )
    testcase_size_to_score.sort(key=lambda x: x[0])
    X = [x[0] for x in testcase_size_to_score]
    Y = [x[1] * 1000 for x in testcase_size_to_score]  # msに変換
    return X, Y
