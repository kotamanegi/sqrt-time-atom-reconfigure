"""各種グラフを作成する関数群"""

from matplotlib import ticker
import matplotlib.figure
import matplotlib.pyplot
import matplotlib
import rsmf
from typing import Literal
from ..models import ExperimentFile
from .config import ALGORITHM_CONFIGS
from .data_extractor import (
    extract_data_points,
    extract_success_rate_data_points,
    extract_execution_time_data_points
)

# LaTeX設定
formatter = rsmf.setup(r"\documentclass[a4paper,10pt,noarxiv]{quantumarticle}")
matplotlib.pyplot.rcParams['text.usetex'] = True

def create_X_testsize_Y_movementdistance_figure(data: list[ExperimentFile], problem_type: Literal['grid', 'arbitrary'], evaluation_type: Literal['linear', 'squared']) -> matplotlib.figure.Figure:
    """テストサイズ vs 移動距離のグラフを作成"""
    formatter.set_default_fontsizes()
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.70)
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS[problem_type]
    
    A = []
    B = []
    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y = extract_data_points(data, algorithm, 'movement_distance_' + evaluation_type)
        
        if i == 0:
            A = Y
        elif i == 1:
            B = Y
            
        ax.plot(X, Y, 
               label=plot_config.labels[i], 
               marker=plot_config.markers[i], 
               linestyle=plot_config.linestyles[i])
    
    if A and B:
        print([B[i] / A[i] for i in range(len(A))])
    
    ax.set_xlabel(r"$n$ (The side length of the atom array)")
    ax.set_ylabel(r"The total parallel displacement distance")
    ax.set_xlim(0, 110)
    ax.set_ylim(0, 4000)
    ax.legend()
    fig.tight_layout()
    return fig


def create_X_atomcount_Y_movementdistance_figure(data: list[ExperimentFile]) -> matplotlib.figure.Figure:
    """原子数 vs 移動距離のグラフを作成"""
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.70)
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS['compress']
    x_transform = lambda x: x * x * 0.5

    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y = extract_data_points(data, algorithm, 'movement_distance', x_transform)
        ax.plot(X, Y, 
               label=plot_config.labels[i], 
               marker=plot_config.markers[i], 
               linestyle=plot_config.linestyles[i])
    
    ax.set_xlabel(r"$b$ (Expected number of atoms)")
    ax.set_ylabel(r"Total parallel displacement")
    ax.set_xlim(0, 5500)
    ax.set_ylim(0, 4000)
    ax.legend()
    fig.tight_layout()
    return fig


def create_X_atomcount_Y_movementdistance_small_figure(data: list[ExperimentFile]) -> matplotlib.figure.Figure:
    """原子数 vs 移動距離のグラフを作成（小さいスケール）"""
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.70)
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS['compress']
    x_transform = lambda x: x * x * 0.5

    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y = extract_data_points(data, algorithm, 'movement_distance', x_transform)
        ax.plot(X, Y, 
               label=plot_config.labels[i], 
               marker=plot_config.markers[i], 
               linestyle=plot_config.linestyles[i])
    
    ax.set_xlabel(r"$b$ (Expected number of atoms)")
    ax.set_ylabel(r"Total parallel displacement")
    ax.set_xlim(0, 5500)
    ax.set_ylim(0, 400)
    ax.legend()
    fig.tight_layout()
    return fig


def create_X_testsize_Y_capturecount_figure(data: list[ExperimentFile]) -> matplotlib.figure.Figure:
    """テストサイズ vs キャプチャ数のグラフを作成"""
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.75)
    ax = fig.add_subplot(111)

    plot_config = ALGORITHM_CONFIGS['full']

    print("Capture Count")
    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y = extract_data_points(data, algorithm, 'number_of_captures')
        if i == 2 or i == 4:
            print(algorithm, Y)
        ax.plot(X, Y, 
               label=plot_config.labels[i], 
               marker=plot_config.markers[i], 
               linestyle=plot_config.linestyles[i])

    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"$p_\alpha$")
    ax.set_xlim(0, 110)
    ax.set_ylim(0, 1100)
    ax.legend()
    fig.tight_layout()
    return fig


def create_X_testsize_Y_failure_rate_figure(data: list[ExperimentFile]) -> matplotlib.figure.Figure:
    """テストサイズ vs 失敗率のグラフを作成"""
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.75)
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS['full']

    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y = extract_success_rate_data_points(data, algorithm)
        ax.plot(X, Y, 
               label=plot_config.labels[i], 
               marker=plot_config.markers[i], 
               linestyle=plot_config.linestyles[i])

    ax.set_xlabel(r"$n$ (grid size)")
    ax.set_ylabel(r"Success rate")
    ax.set_xlim(0, 110)
    ax.set_ylim(0.95, 1.01)
    ax.legend()
    fig.tight_layout()
    return fig


def create_X_testsize_Y_execution_time_figure(data: list[ExperimentFile]) -> matplotlib.figure.Figure:
    """テストサイズ vs 実行時間のグラフを作成"""
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.75)
    ax = fig.add_subplot(111)
    
    plot_config_arbitrary = ALGORITHM_CONFIGS['arbitrary']
    plot_config_grid = ALGORITHM_CONFIGS['grid']
    
    # Plot arbitrary algorithms
    for i, algorithm in enumerate(plot_config_arbitrary.algorithms):
        X, Y = extract_execution_time_data_points(data, algorithm)
        ax.plot(X, Y, 
               label=plot_config_arbitrary.labels[i], 
               marker=plot_config_arbitrary.markers[i], 
               linestyle=plot_config_arbitrary.linestyles[i])
    
    # Plot grid algorithms
    for i, algorithm in enumerate(plot_config_grid.algorithms):
        X, Y = extract_execution_time_data_points(data, algorithm)
        ax.plot(X, Y, 
               label=plot_config_grid.labels[i], 
               marker=plot_config_grid.markers[i], 
               linestyle=plot_config_grid.linestyles[i])

    ax.set_xlabel(r"$n$ (grid size)")
    ax.set_ylabel(r"Elapsed walltime [ms]")
    ax.set_xlim(0, 110)
    ax.set_ylim(0, 1)
    ax.legend()
    fig.tight_layout()
    return fig

def create_X_atomcount_Y_breakeven_figure(data: list[ExperimentFile], problem_type: Literal['grid', 'arbitrary'], evaluation_type: Literal['linear', 'squared']) -> matplotlib.figure.Figure:
    # まず各手法の移動回数と原子数を抽出し、平均値を発見する
    plot_config = ALGORITHM_CONFIGS[problem_type]

    # Xの値ごとにalgorithmごとの移動距離を抽出
    plot_info: dict[int, list[list[float]]] = {}
    for i , algorithm in enumerate(plot_config.algorithms):
        X, Y_dist = extract_data_points(data, algorithm, f'movement_distance_{evaluation_type}')
        X2, Y_captures = extract_data_points(data, algorithm, 'number_of_captures')
        plot_info[algorithm] = [X, Y_dist, Y_captures]

    X = plot_info[plot_config.algorithms[0]][0]
    VS_value = []
    for i in range(len(X)):
        nameA = f'proposed_{problem_type}_reconfiguration'
        nameB = f'{problem_type}_tetris'
        dist_diff = plot_info[nameA][1][i] - plot_info[nameB][1][i]
        capture_diff = plot_info[nameB][2][i] - plot_info[nameA][2][i]
        VS_value.append(dist_diff / capture_diff if capture_diff != 0 else 0)

    X = [x * x * 0.5 for x in X]  # 原子数に変換

    with open("debug_breakeven.txt", "w") as f: 
        f.write(str(plot_info))
        f.write(str(X))
        f.write(str(VS_value))

    fig: matplotlib.figure.Figure = formatter.figure()
    ax = fig.add_subplot(111)
    ax.plot(X, VS_value, label='Proposed Grid vs Tetris', marker='o', linestyle='solid')
    
    # 曲線の上の領域を赤色で塗りつぶし（既存手法が良い領域）
    ax.fill_between(X, VS_value, max(VS_value) if VS_value else 0, alpha=0.3, color='red', interpolate=True)
    
    # 曲線の下の領域を緑色で塗りつぶし（提案手法が良い領域）
    ax.fill_between(X, VS_value, min(VS_value) if VS_value else 0, alpha=0.3, color='green', interpolate=True)
    
    # 領域の説明テキストを追加
    if VS_value:
        max_val = max(VS_value)
        
        X_max = X[-1]

        # 赤色領域（上部）にテキスト
        ax.text(500, max_val * 0.5, 'Tetris algorithm\nis better', 
                ha='center', va='center', fontsize=10, 
                bbox=dict(boxstyle='round,pad=0.3', facecolor='white', alpha=0.8))
        
        # 緑色領域（下部）にテキスト
        ax.text(50000, 2, 'Proposed algorithm\nis better', 
                ha='center', va='center', fontsize=10,
                bbox=dict(boxstyle='round,pad=0.3', facecolor='white', alpha=0.8))
    
    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"Break-even point")
    ax.set_xscale('log')
    ax.set_yscale('log', base=2) 

    minor_locator_x = ticker.LogLocator(subs=(2, 5), numticks=12)
    ax.xaxis.set_minor_locator(minor_locator_x)
    ax.grid(which='both', linestyle='--')

    fig.tight_layout()
    return fig

def create_X_atomcount_Y_reconfiguration_time_loglog_figure(data: list[ExperimentFile], capture_time: float, adjacent_move_time: float, problem_type: Literal['grid', 'arbitrary']) -> matplotlib.figure.Figure:
    """テストサイズ vs 再構成時間のグラフを作成"""
    fig: matplotlib.figure.Figure = formatter.figure()
    ax = fig.add_subplot(111)

    plot_config = ALGORITHM_CONFIGS[problem_type]

    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y_dist_linear = extract_data_points(data, algorithm, f'movement_distance_linear')
        X, Y_dist_squared = extract_data_points(data, algorithm, f'movement_distance_squared')
        X = [x * x * 0.5 for x in X]  # 原子数に変換
        X2, Y_captures = extract_data_points(data, algorithm, 'number_of_captures')
        Y_total_linear = [capture_time * Y_captures[j] + adjacent_move_time * Y_dist_linear[j] for j in range(len(Y_captures))]

        if Y_dist_linear != Y_dist_squared:
            ax.plot(X, Y_total_linear, 
                label=plot_config.labels[i] + ' (linear)', 
                marker=plot_config.markers[i], 
                color=plot_config.colors[i],
                linestyle=plot_config.linestyles[i])
    
            Y_total_squared = [capture_time * Y_captures[j] + adjacent_move_time * Y_dist_squared[j] for j in range(len(Y_captures))]
            ax.plot(X, Y_total_squared, 
                   label=plot_config.labels[i] + ' (squared)', 
                   marker=plot_config.markers[i], 
                     color=plot_config.colors[i],
                   linestyle='dotted')
        else:
            ax.plot(X, Y_total_linear, 
                   label=plot_config.labels[i], 
                   marker=plot_config.markers[i], 
                     color=plot_config.colors[i],
                   linestyle=plot_config.linestyles[i])

    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"Reconfiguration time [ms]")
    ax.set_xscale('log')
    ax.set_yscale('log')
    
    minor_locator_x = ticker.LogLocator(subs=(2, 5), numticks=12)
    minor_locator_y = ticker.LogLocator(subs=(2, 5), numticks=12)
    ax.xaxis.set_minor_locator(minor_locator_x)
    ax.yaxis.set_minor_locator(minor_locator_y)
    ax.grid(which='both', linestyle='--')
    
    ax.legend()
    fig.tight_layout()
    return fig



def create_X_atomcount_Y_travel_distance_loglog_figure(data: list[ExperimentFile], problem_type: Literal['grid', 'arbitrary']) -> matplotlib.figure.Figure:
    """テストサイズ vs 移動距離のloglogグラフを作成"""
    formatter.set_default_fontsizes()
    fig: matplotlib.figure.Figure = formatter.figure()
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS[problem_type]
    
    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y_linear = extract_data_points(data, algorithm, 'movement_distance_linear')
        X = [x * x * 0.5 for x in X]  # 原子数に変換
        _, Y_squared = extract_data_points(data, algorithm, 'movement_distance_squared')
        if(Y_linear != Y_squared):
            ax.plot(X, Y_linear, 
               label=plot_config.labels[i] + ' (linear)', 
               marker=plot_config.markers[i], 
                color=plot_config.colors[i],
               linestyle=plot_config.linestyles[i])
            ax.plot(X, Y_squared, 
                   label=plot_config.labels[i] + ' (squared)', 
                   marker=plot_config.markers[i], 
                   color=plot_config.colors[i],
                   linestyle='dotted')
        else:
            ax.plot(X, Y_linear, 
                   label=plot_config.labels[i], 
                   marker=plot_config.markers[i], 
                   color=plot_config.colors[i],
                   linestyle=plot_config.linestyles[i])
    
    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"Total travel distance")
    ax.set_xscale('log')
    ax.set_yscale('log')

    minor_locator_x = ticker.LogLocator(subs=(2, 5), numticks=12)
    minor_locator_y = ticker.LogLocator(subs=(2, 5), numticks=12)
    ax.yaxis.set_minor_locator(minor_locator_y)
    ax.xaxis.set_minor_locator(minor_locator_x)
    ax.grid(which='both', linestyle='--')

    ax.legend()
    fig.tight_layout()
    return fig



def create_X_atomcount_Y_travel_distance_figure(data: list[ExperimentFile], problem_type: Literal['grid', 'arbitrary']) -> matplotlib.figure.Figure:
    """テストサイズ vs 移動距離のグラフを作成"""
    formatter.set_default_fontsizes()
    fig: matplotlib.figure.Figure = formatter.figure()
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS[problem_type]
    
    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y_linear = extract_data_points(data, algorithm, 'movement_distance_linear')
        X = [x * x * 0.5 for x in X]  # 原子数に変換
        _, Y_squared = extract_data_points(data, algorithm, 'movement_distance_squared')
        if(Y_linear != Y_squared):
            ax.plot(X, Y_linear, 
               label=plot_config.labels[i] + ' (linear)', 
               marker=plot_config.markers[i], 
                color=plot_config.colors[i],
               linestyle=plot_config.linestyles[i])
            ax.plot(X, Y_squared, 
                   label=plot_config.labels[i] + ' (squared)', 
                   marker=plot_config.markers[i], 
                   color=plot_config.colors[i],
                   linestyle='dotted')
        else:
            ax.plot(X, Y_linear, 
                   label=plot_config.labels[i], 
                   marker=plot_config.markers[i], 
                   color=plot_config.colors[i],
                   linestyle=plot_config.linestyles[i])

    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"Total travel distance")
    ax.set_xscale('log')
    
    minor_locator_x = ticker.LogLocator(subs=(2, 5), numticks=12)
    ax.xaxis.set_minor_locator(minor_locator_x)
    ax.grid(which='both', linestyle='--')
    
    ax.set_ylim(0, 1000)
    ax.set_xlim(20, 22000)
    ax.legend()
    fig.tight_layout()
    return fig





def create_X_atomcount_Y_op_count_figure(data: list[ExperimentFile], problem_type: Literal['grid', 'arbitrary']) -> matplotlib.figure.Figure:
    """テストサイズ vs 演算回数のグラフを作成"""
    formatter.set_default_fontsizes()
    fig: matplotlib.figure.Figure = formatter.figure()
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS[problem_type]
    
    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y = extract_data_points(data, algorithm, 'number_of_captures')
        X = [x * x * 0.5 for x in X]  # 原子数に変換

        ax.plot(X, Y, 
               label=plot_config.labels[i], 
               marker=plot_config.markers[i], 
               linestyle=plot_config.linestyles[i])
    
    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"Total travel distance")
    ax.set_xscale('log')
    
    minor_locator_x = ticker.LogLocator(subs=(2, 5), numticks=12)
    ax.xaxis.set_minor_locator(minor_locator_x)
    ax.grid(which='both', linestyle='--')
    
    ax.set_ylim(0, 1000)
    ax.set_xlim(20, 22000)
    ax.legend()
    fig.tight_layout()
    return fig


def create_X_atomcount_Y_moved_atoms_figure(data: list[ExperimentFile], problem_type: Literal['grid', 'arbitrary']) -> matplotlib.figure.Figure:
    """テストサイズ vs 移動した原子数のグラフを作成"""
    formatter.set_default_fontsizes()
    fig: matplotlib.figure.Figure = formatter.figure()
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS[problem_type]
    
    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y = extract_data_points(data, algorithm, 'avg_moved_atoms')
        X = [x * x * 0.5 for x in X]  # 原子数に変換

        ax.plot(X, Y, 
               label=plot_config.labels[i], 
               marker=plot_config.markers[i], 
               linestyle=plot_config.linestyles[i])
    
    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"Average number of moved atoms")
    ax.set_xscale('log')
    ax.set_yscale('log')
    
    minor_locator_x = ticker.LogLocator(subs=(2, 5), numticks=12)
    ax.xaxis.set_minor_locator(minor_locator_x)
    ax.grid(which='both', linestyle='--')
    
    ax.set_ylim(0, 500)
    ax.set_xlim(20, 22000)
    ax.legend()
    fig.tight_layout()
    return fig

def create_X_atomcount_Y_avg_moved_distance_figure(data: list[ExperimentFile], problem_type: Literal['grid', 'arbitrary']) -> matplotlib.figure.Figure:
    """テストサイズ vs 移動した原子数のグラフを作成"""
    formatter.set_default_fontsizes()
    fig: matplotlib.figure.Figure = formatter.figure()
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS[problem_type]
    
    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y = extract_data_points(data, algorithm, 'avg_moved_distance')
        X = [x * x * 0.5 for x in X]  # 原子数に変換

        ax.plot(X, Y, 
               label=plot_config.labels[i], 
               marker=plot_config.markers[i], 
               linestyle=plot_config.linestyles[i])
    
    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"Average moved distance")
    ax.set_xscale('log')
    ax.set_yscale('log')
    
    minor_locator_x = ticker.LogLocator(subs=(2, 5), numticks=12)
    ax.xaxis.set_minor_locator(minor_locator_x)
    ax.grid(which='both', linestyle='--')
    
    ax.set_ylim(0.5, 50)
    ax.set_xlim(20, 22000)
    ax.legend()
    fig.tight_layout()
    return fig


def create_X_atomcount_Y_op_count_loglog_figure(data: list[ExperimentFile], problem_type: Literal['grid', 'arbitrary']) -> matplotlib.figure.Figure:
    """テストサイズ vs 演算回数のloglogグラフを作成"""
    formatter.set_default_fontsizes()
    fig: matplotlib.figure.Figure = formatter.figure()
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS[problem_type]
    
    A = []
    B = []
    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y = extract_data_points(data, algorithm, 'number_of_captures')
        X = [x * x * 0.5 for x in X]  # 原子数に変換
        print(len(X))

        if i == 0:
            A = Y
        elif i == 1:
            B = Y
            
        ax.plot(X, Y, 
               label=plot_config.labels[i], 
               marker=plot_config.markers[i], 
               linestyle=plot_config.linestyles[i])
    
    if A and B:
        print([B[i] / A[i] for i in range(len(A))])
    
    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"Total travel distance")
    ax.set_xscale('log')
    ax.set_yscale('log')
    
    minor_locator_x = ticker.LogLocator(subs=(2, 5), numticks=12)
    minor_locator_y = ticker.LogLocator(subs=(2, 5), numticks=12)
    ax.yaxis.set_minor_locator(minor_locator_y)
    ax.xaxis.set_minor_locator(minor_locator_x)
    ax.grid(which='both', linestyle='--')
    
    ax.legend()
    fig.tight_layout()
    return fig


def create_X_atomcount_Y_avg_moved_count_per_atom_figure(data: list[ExperimentFile], problem_type: Literal['grid', 'arbitrary']) -> matplotlib.figure.Figure:
    """テストサイズ vs 原子あたりの平均移動回数のグラフを作成"""
    formatter.set_default_fontsizes()
    fig: matplotlib.figure.Figure = formatter.figure()
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS[problem_type]
    
    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y = extract_data_points(data, algorithm, 'avg_moved_count_per_atom')
        X = [x * x * 0.5 for x in X]  # 原子数に変換

        ax.plot(X, Y, 
               label=plot_config.labels[i], 
               marker=plot_config.markers[i], 
               linestyle=plot_config.linestyles[i])
    
    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"Average moved count per atom")
    ax.set_xscale('log')
    ax.set_yscale('log')
    
    minor_locator_x = ticker.LogLocator(subs=(2, 5), numticks=12)
    ax.xaxis.set_minor_locator(minor_locator_x)
    ax.grid(which='both', linestyle='--')
    
    ax.set_ylim(0.1, 100)
    ax.set_xlim(20, 22000)
    ax.legend()
    fig.tight_layout()
    return fig


def create_X_atomcount_Y_travel_distance_row_wise_figure(data: list[ExperimentFile], problem_type: Literal['part_random_rowwise_reconfiguration', 'part_gather_rowwise_reconfiguration']) -> matplotlib.figure.Figure:
    """テストサイズ vs 移動距離のグラフを作成"""
    formatter.set_default_fontsizes()
    fig: matplotlib.figure.Figure = formatter.figure()
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS[problem_type]
    
    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y_linear = extract_data_points(data, algorithm, 'movement_distance_linear', problem_type=problem_type)
        X = [x * x * 0.5 for x in X]  # 原子数に変換
        _, Y_squared = extract_data_points(data, algorithm, 'movement_distance_squared', problem_type=problem_type)
        if(Y_linear != Y_squared):
            ax.plot(X, Y_linear, 
               label=plot_config.labels[i] + ' (linear)', 
               marker=plot_config.markers[i], 
                color=plot_config.colors[i],
               linestyle=plot_config.linestyles[i])
            ax.plot(X, Y_squared, 
                   label=plot_config.labels[i] + ' (squared)', 
                   marker=plot_config.markers[i], 
                   color=plot_config.colors[i],
                   linestyle='dotted')
        else:
            ax.plot(X, Y_linear, 
                   label=plot_config.labels[i], 
                   marker=plot_config.markers[i], 
                   color=plot_config.colors[i],
                   linestyle=plot_config.linestyles[i])

    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"Total travel distance")
    ax.set_xscale('log')
    ax.set_yscale('log')
    
    minor_locator_x = ticker.LogLocator(subs=(2, 5), numticks=12)
    ax.xaxis.set_minor_locator(minor_locator_x)
    ax.grid(which='both', linestyle='--')
    
    ax.set_ylim(0, 100000)
    ax.set_xlim(20, 22000)
    ax.legend()
    fig.tight_layout()
    return fig

def create_X_atomcount_Y_success_rate_figure(data: list[ExperimentFile], problem_type: Literal['arbitrary', 'grid']) -> matplotlib.figure.Figure:
    """テストサイズ vs 成功率のグラフを作成"""
    formatter.set_default_fontsizes()
    fig: matplotlib.figure.Figure = formatter.figure()
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS[problem_type]
    
    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y = extract_success_rate_data_points(data, algorithm)
        X = [x * x * 0.5 for x in X]  # 原子数に変換

        ax.plot(X, Y, 
               label=plot_config.labels[i], 
               marker=plot_config.markers[i], 
               linestyle=plot_config.linestyles[i])
    
    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"Success rate")
    ax.set_xscale('log')
    
    minor_locator_x = ticker.LogLocator(subs=(2, 5), numticks=12)
    ax.xaxis.set_minor_locator(minor_locator_x)
    ax.grid(which='both', linestyle='--')
    
    ax.set_ylim(0.8, 1.01)
    ax.set_xlim(20, 22000)
    ax.legend()
    fig.tight_layout()
    return fig

def create_X_atomcount_Y_avg_moved_count_per_atom_figure(data: list[ExperimentFile], problem_type: Literal['grid', 'arbitrary']) -> matplotlib.figure.Figure:
    """テストサイズ vs 原子あたりの平均移動回数のグラフを作成"""
    formatter.set_default_fontsizes()
    fig: matplotlib.figure.Figure = formatter.figure()
    ax = fig.add_subplot(111)
    
    plot_config = ALGORITHM_CONFIGS[problem_type]
    
    for i, algorithm in enumerate(plot_config.algorithms):
        X, Y = extract_data_points(data, algorithm, 'avg_moved_count_per_atom')
        X = [x * x * 0.5 for x in X]  # 原子数に変換

        print(X, Y)
        ax.plot(X, Y, 
               label=plot_config.labels[i], 
               marker=plot_config.markers[i], 
               linestyle=plot_config.linestyles[i])
    
    ax.set_xlabel(r"Expected number of atoms")
    ax.set_ylabel(r"Average moved count per atom")
    ax.set_xscale('log')
    ax.set_yscale('log')
    
    minor_locator_x = ticker.LogLocator(subs=(2, 5), numticks=12)
    ax.xaxis.set_minor_locator(minor_locator_x)
    ax.grid(which='both', linestyle='--')
    
    ax.set_ylim(0.1, 100)
    ax.set_xlim(20, 22000)
    ax.legend()
    fig.tight_layout()
    return fig