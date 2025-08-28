import os
from .models import Config, TestcaseGenerationSeed, Analysis, ExperimentFile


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
