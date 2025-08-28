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
        algorithms=["proposed_grid_reconfiguration", "tetris"],
        labels=["Proposed Grid", "Tetris"],
        markers=['o', 's'],
        colors=['#1f77b4', '#ff7f0e'],
        linestyles=["solid", "solid"]
    ),
    'arbitrary': PlotConfig(
        algorithms=["proposed_arbitrary_reconfiguration"],
        labels=["Proposed Arbitrary"],
        markers=['o'],
        colors=['#2ca02c'],
        linestyles=["solid"]
    )
}
