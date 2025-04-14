import matplotlib.figure
import matplotlib.pyplot
import typer
import os
import subprocess
from rich import print
from pydantic import BaseModel
import rsmf
import matplotlib

app = typer.Typer()

@app.command()
def main(name: str):
    print(f"Hello {name}")

@app.command("build")
def build_project():
    print(f"[bold green]Building project...[/bold green]")
    subprocess.run("make build", shell=True)


@app.command("run_experiment")
def run_experiment(path: str):
    build_project()
    print(f"[bold green]Running experiments at {path}... [/bold green]")
    for pathname, dirnames, filenames in os.walk(path):
        for filename in filenames:
            if filename != "config.json":
                continue
            filepath = os.path.join(pathname, filename)
            print("[yellow]> Running experiment on file: " + filepath + "[/yellow]")
            proc = subprocess.run(f"./build/entrypoint {filepath}", shell=True)
            if proc.returncode != 0:
                print("[bold red]Error running experiment![/bold red]")
                print("[bold red]Exiting...[/bold red]")
                return
            print("[green]Experiment completed successfully![/green]")

class Config(BaseModel):
    log_path: str
    testcase_path: str
    result_path: str
    analysis_path: str
    skip_output_result: bool
    algorithm: str

class Testcase(BaseModel):
    h: int
    w: int
    count: int
    seed: int

class SingleEvaluation(BaseModel):
    success: bool
    number_of_captures: int
    movement_distance: int

class Analysis(BaseModel):
    success: bool
    elapsed_wall_time_seconds: float
    elapsed_cpu_time_seconds: float
    scores_per_instance: list[SingleEvaluation]

class ExperimentFile(BaseModel):
    name: str
    config: Config
    testcase: Testcase
    analysis: Analysis

@app.command("create_configures")
def create_configures(path: str):
    print(f"[bold green]Creating configures...[/bold green]")

    testcaselist = []
    for i in range(1, 11):
        testcase = Testcase(h=i * 10, w=i * 10, count=1000, seed=998244353)
        testcaselist.append(testcase)
    
    algorithms = ["proposed_full", "proposed_shortcut", "tetris", "origami", "proposed_origami"]
    for algorithm in algorithms:
        for testcase in testcaselist:
            new_path = os.path.join(path, f"{algorithm}_{testcase.h}_{testcase.w}")
            config = Config(
                log_path=os.path.join(new_path, "log.json"),
                testcase_path=os.path.join(new_path, "testcase.json"),
                result_path=os.path.join(new_path, "result.json"),
                analysis_path=os.path.join(new_path, "analysis.json"),
                skip_output_result=True,
                algorithm=algorithm
            )
            os.makedirs(new_path, exist_ok=True)
            with open(new_path + "/config.json", "w") as f:
                f.write(config.model_dump_json())
            with open(new_path + "/testcase.json", "w") as f:
                f.write(testcase.model_dump_json())

def load_analysises(path: str) -> list[ExperimentFile]:
    analysises = []
    for pathname, dirnames, filenames in os.walk(path):
        analysis = None
        config = None
        testcase = None
        for filename in filenames:
            if filename not in {"analysis.json", "config.json", "testcase.json"}:
                continue
            filepath = os.path.join(pathname, filename)
            if filename == "config.json":
                with open(filepath, "r") as f:
                    config = Config.parse_raw(f.read())
            elif filename == "analysis.json":
                with open(filepath, "r") as f:
                    analysis = Analysis.parse_raw(f.read())
            elif filename == "testcase.json":
                with open(filepath, "r") as f:
                    testcase = Testcase.parse_raw(f.read())
        if analysis and config and testcase:
            analysises.append(ExperimentFile(name=pathname, config=config, analysis=analysis, testcase=testcase))
    return analysises

formatter = rsmf.setup(r"\documentclass[a4paper,12pt,noarxiv]{quantumarticle}")
matplotlib.pyplot.rcParams['text.usetex'] = True

def create_X_testsize_Y_movementdistance_figure(data: list[ExperimentFile]) -> matplotlib.figure.Figure:
    formatter.set_default_fontsizes()
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.70)
    ax = fig.add_subplot(111)
    algorithms = ["proposed_full", "tetris"]
    label = ["Proposed", "Tetris"]
    markers = ['o', 's', '^', 'x', '+']
    linestyles = ["solid", "dotted"]

    for algorithm in algorithms:
        testcase_size_to_score = []
        for exp in data:
            if exp.config.algorithm != algorithm:
                continue
            score = 0
            count = 0
            for single in exp.analysis.scores_per_instance:
                if not single.success:
                    continue
                score += single.movement_distance
                count += 1
            if count == 0:
                continue
            score /= count
            testcase_size_to_score.append((exp.testcase.h, score))
        testcase_size_to_score.sort(key=lambda x: x[0])
        X = [x[0] for x in testcase_size_to_score]
        Y = [x[1] for x in testcase_size_to_score]
        i = algorithms.index(algorithm)
        ax.plot(X, Y, label=label[i], marker=markers[i], linestyle=linestyles[i])
    
    ax.set_xlabel(r"$n$ (The length of the initial atom array)")
    ax.set_ylabel(r"Cost")
    ax.set_xlim(0, 110)
    ax.set_ylim(0, 4000)
    ax.legend()
    fig.tight_layout()
    return fig


def create_X_atomcount_Y_movementdistance_figure(data: list[ExperimentFile]) -> matplotlib.figure.Figure:
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.70)
    ax = fig.add_subplot(111)
    algorithms = ["proposed_full", "tetris"]
    label = ["Proposed", "Tetris"]
    markers = ['o', 's', '^', 'x', '+']
    linestyles = ["solid", "dotted"]

    for algorithm in algorithms:
        testcase_size_to_score = []
        for exp in data:
            if exp.config.algorithm != algorithm:
                continue
            score = 0
            count = 0
            for single in exp.analysis.scores_per_instance:
                if not single.success:
                    continue
                score += single.movement_distance
                count += 1
            if count == 0:
                continue
            score /= count
            testcase_size_to_score.append((exp.testcase.h, score))
        testcase_size_to_score.sort(key=lambda x: x[0])
        X = [x[0] * x[0] * 0.5 for x in testcase_size_to_score]
        Y = [x[1] for x in testcase_size_to_score]
        i = algorithms.index(algorithm)
        ax.plot(X, Y, label=label[i], marker=markers[i], linestyle=linestyles[i])
    
    ax.set_xlabel(r"$b$ (The expected number of atoms)")
    ax.set_ylabel(r"Cost")
    ax.set_xlim(0, 5500)
    ax.set_ylim(0, 4000)
    ax.legend()
    fig.tight_layout()
    return fig

def create_X_testsize_Y_capturecount_figure(data: list[ExperimentFile]) -> matplotlib.figure.Figure:
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.75)
    ax = fig.add_subplot(111)
    algorithms = ["proposed_full", "proposed_shortcut", "tetris"]
    markers = ['o', 's', '^', 'x', '+']
    linestyles = ["solid", "dashed", "dotted"]

    for algorithm in algorithms:
        testcase_size_to_score = []
        for exp in data:
            if exp.config.algorithm != algorithm:
                continue
            score = 0
            count = 0
            for single in exp.analysis.scores_per_instance:
                if not single.success:
                    continue
                score += single.number_of_captures
                count += 1
            if count == 0:
                continue
            score /= count
            testcase_size_to_score.append((exp.testcase.h, score))
        testcase_size_to_score.sort(key=lambda x: x[0])
        X = [x[0] for x in testcase_size_to_score]
        Y = [x[1] for x in testcase_size_to_score]
        i = algorithms.index(algorithm)
        ax.plot(X, Y, label=algorithm, marker=markers[i], linestyle=linestyles[i])
    
    ax.set_xlabel(r"$n$ (grid size)")
    ax.set_ylabel(r"$p_\alpha$")
    ax.set_xlim(0, 110)
    ax.set_ylim(0, 1100)
    ax.legend()
    fig.tight_layout()
    return fig

def create_X_testsize_Y_failure_rate_figure(data: list[ExperimentFile]) -> matplotlib.figure.Figure:
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.75)
    ax = fig.add_subplot(111)
    algorithms = ["proposed_full", "proposed_shortcut", "tetris"]
    markers = ['o', 's', '^', 'x', '+']
    linestyles = ["solid", "dashed", "dotted"]

    for algorithm in algorithms:
        testcase_size_to_score = []
        for exp in data:
            if exp.config.algorithm != algorithm:
                continue
            score = 0
            count = 0
            for single in exp.analysis.scores_per_instance:
                count += 1
                if single.success:
                    score += 1
            if count == 0:
                continue
            score /= count
            score = 1 - score
            testcase_size_to_score.append((exp.testcase.h, score))
        testcase_size_to_score.sort(key=lambda x: x[0])
        X = [x[0] for x in testcase_size_to_score]
        Y = [x[1] for x in testcase_size_to_score]
        i = algorithms.index(algorithm)
        ax.plot(X, Y, label=algorithm, marker=markers[i], linestyle=linestyles[i])
    
    ax.set_xlabel(r"$n$ (grid size)")
    ax.set_ylabel(r"Failure rate")
    ax.set_xlim(0, 110)
    ax.set_ylim(0, 0.05)
    ax.legend()
    fig.tight_layout()
    return fig

def create_X_testsize_Y_execution_time_figure(data: list[ExperimentFile]) -> matplotlib.figure.Figure:
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.75)
    ax = fig.add_subplot(111)
    algorithms = ["proposed_full", "proposed_shortcut", "tetris"]
    markers = ['o', 's', '^', 'x', '+']
    linestyles = ["solid", "dashed", "dotted"]

    for algorithm in algorithms:
        testcase_size_to_score = []
        for exp in data:
            if exp.config.algorithm != algorithm:
                continue
            if len(exp.analysis.scores_per_instance) == 0:
                continue
            testcase_size_to_score.append(
                (exp.testcase.h, exp.analysis.elapsed_wall_time_seconds / len(exp.analysis.scores_per_instance))
            )
        testcase_size_to_score.sort(key=lambda x: x[0])
        X = [x[0] for x in testcase_size_to_score]
        Y = [x[1] * 1000 for x in testcase_size_to_score]
        i = algorithms.index(algorithm)
        ax.plot(X, Y, label=algorithm, marker=markers[i], linestyle=linestyles[i])
    
    ax.set_xlabel(r"$n$ (grid size)")
    ax.set_ylabel(r"Elapsed walltime [ms]")
    ax.set_xlim(0, 110)
    ax.set_ylim(0, 3.1)
    ax.legend()
    fig.tight_layout()
    return fig

@app.command("generate_report")
def generate_report(path: str):
    print(f"[bold green]Generating report...[/bold green]")
    data = load_analysises(path)
    os.makedirs(os.path.join(path, "figures"), exist_ok=True)
    fig = create_X_testsize_Y_movementdistance_figure(data)
    fig.savefig(os.path.join(path, "figures/X_testsize_Y_movementdistance.pdf"))
    fig = create_X_atomcount_Y_movementdistance_figure(data)
    fig.savefig(os.path.join(path, "figures/X_atomcount_Y_movementdistance.pdf"))
    fig = create_X_testsize_Y_capturecount_figure(data)
    fig.savefig(os.path.join(path, "figures/X_testsize_Y_capturecount.pdf"))
    fig = create_X_testsize_Y_failure_rate_figure(data)
    fig.savefig(os.path.join(path, "figures/X_testsize_Y_failureRate.pdf"))
    fig = create_X_testsize_Y_execution_time_figure(data)
    fig.savefig(os.path.join(path, "figures/X_testsize_Y_executionTime.pdf"))

def gogo(x: ExperimentFile):
    score_heikin = 0
    count = 0
    for single in x.analysis.scores_per_instance:
        if not single.success:
            continue
        # Assuming single.score exists, but it's not declared above.
        # Provide your own logic if needed.
        score_heikin += single.score
        count += 1
    if count == 0:
        return 0
    return score_heikin / count

@app.command("hook")
def hook(path: str):
    data = load_analysises(path)
    algorithms = ["proposed_full", "proposed_shortcut", "tetris"]
    data_100x100: list[ExperimentFile] = []
    for algorithm in algorithms:
        for exp in data:
            if exp.testcase.h == 100 and exp.testcase.w == 100 and exp.config.algorithm == algorithm:
                data_100x100.append(exp)
    proposed_full = data_100x100[0]
    proposed_shortcut = data_100x100[1]
    tetris = data_100x100[2]
    print(gogo(proposed_full))
    print(gogo(proposed_shortcut))
    print(gogo(tetris))

if __name__ == "__main__":
    app()
