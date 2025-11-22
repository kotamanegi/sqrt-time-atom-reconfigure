"""グラフ作成用の設定クラスと定数"""

from dataclasses import dataclass


@dataclass
class PlotConfig:
    algorithms: list[str]
    labels: list[str]
    markers: list[str]
    colors: list[str]
    linestyles: list[str]


@dataclass
class AxisConfig:
    xlabel: str
    ylabel: str
    xlim: tuple[float, float]
    ylim: tuple[float, float]


# 共通設定
ALGORITHM_CONFIGS = {
    'grid': PlotConfig(
        algorithms=["proposed_grid_reconfiguration", "grid_tetris"],
        labels=["Proposed Grid", "Tetris"],
        markers=['o', 's'],
        colors=['#1f77b4', '#ff7f0e'],
        linestyles=["solid", "solid"]
    ),
    'arbitrary': PlotConfig(
        algorithms=["proposed_arbitrary_reconfiguration", "arbitrary_tetris"],
        labels=["Proposed Arbitrary", "Refined Tetris"],
        markers=['o', 's'],
        colors=['#2ca02c', '#d62728'],
        linestyles=["solid", "solid"]
    ),
    'part_random_rowwise_reconfiguration': PlotConfig(
        algorithms=["proposed_part_rowwise_only", "tetris_rowwise_only"],
        labels=["Proposed", "Tetris"],
        markers=['o', 's'],
        colors=['#9467bd', '#8c564b'],
        linestyles=["solid", "solid"]
    ),
    'part_gather_rowwise_reconfiguration': PlotConfig(
        algorithms=["proposed_part_rowwise_only", "tetris_rowwise_only"],
        labels=["Proposed", "Tetris"],
        markers=['o', 's'],
        colors=['#e377c2', '#7f7f7f'],
        linestyles=["solid", "solid"]
    ),
}
