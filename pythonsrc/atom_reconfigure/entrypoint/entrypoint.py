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
            # only run experiments on config files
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
    score: int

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
    
    algorithms = ["proposed_full", "proposed_shortcut", "tetris"]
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
            if filename != "analysis.json" and filename != "config.json" and filename != "testcase.json":
                continue
            if filename == "config.json":
                filepath = os.path.join(pathname, filename)
                with open(filepath, "r") as f:
                    config = Config.parse_raw(f.read())
            if filename == "analysis.json":
                filepath = os.path.join(pathname, filename)
                with open(filepath, "r") as f:
                    analysis = Analysis.parse_raw(f.read())
            if filename == "testcase.json":
                filepath = os.path.join(pathname, filename)
                with open(filepath, "r") as f:
                    testcase = Testcase.parse_raw(f.read())
        if analysis and config and testcase:
            analysises.append(ExperimentFile(name=pathname, config=config, analysis=analysis, testcase=testcase))
    return analysises

formatter = rsmf.setup(r"\documentclass[a4paper,11pt,noarxiv]{quantumarticle}")
matplotlib.pyplot.rcParams['text.usetex'] = True

def create_X_testsize_Y_score_figure(data: list[ExperimentFile]) -> matplotlib.figure.Figure:
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.75)
    ax = fig.add_subplot(111)
    # label by algorithm
    algorithms = ["proposed_full", "proposed_shortcut", "tetris"]
    markers = ['o', 's', '^']

    for algorithm in algorithms:
        # X axis is testcase grid size (testcase.h)
        testcase_size_to_score = []
        for exp in data:
            if(exp.config.algorithm != algorithm):
                continue
            score = 0
            count = 0
            for single in exp.analysis.scores_per_instance:
                if single.success == False:
                    continue
                score += single.score
                count += 1
                
            score /= count
            testcase_size_to_score.append((exp.testcase.h, score))
        testcase_size_to_score.sort(key=lambda x: x[0])
        X = [x[0] for x in testcase_size_to_score]
        Y = [x[1] for x in testcase_size_to_score]
        ax.plot(X, Y, label=algorithm, marker=markers[algorithms.index(algorithm)])
    
    # add captions.
    ax.set_xlabel(r"$n$ (grid size)")
    ax.set_ylabel(r"$t_2$ (time elapsed)")
    ax.set_title(r"Transportation Distance $t_2$")
    ax.set_xlim(0, 110)
    ax.set_ylim(0, 4000)
    ax.legend()
    fig.tight_layout()

    return fig

def create_X_testsize_Y_failure_rate_figure(data: list[ExperimentFile]) -> matplotlib.figure.Figure:
    fig: matplotlib.figure.Figure = formatter.figure(aspect_ratio=0.75)
    ax = fig.add_subplot(111)
    # label by algorithm
    algorithms = ["proposed_full", "proposed_shortcut", "tetris"]
    markers = ['o', 's', '^']

    for algorithm in algorithms:
        # X axis is testcase grid size (testcase.h)
        testcase_size_to_score = []
        for exp in data:
            if(exp.config.algorithm != algorithm):
                continue
            score = 0
            count = 0
            for single in exp.analysis.scores_per_instance:
                count += 1
                if single.success == False:
                    continue
                score += 1
                
            score /= count
            score = 1 - score
            testcase_size_to_score.append((exp.testcase.h, score))
        testcase_size_to_score.sort(key=lambda x: x[0])
        X = [x[0] for x in testcase_size_to_score]
        Y = [x[1] for x in testcase_size_to_score]
        ax.plot(X, Y, label=algorithm, marker=markers[algorithms.index(algorithm)])
    
    # add captions.
    ax.set_xlabel(r"$n$ (grid size)")
    ax.set_ylabel(r"Failure rate")
    ax.set_title(r"Failure rate")
    ax.set_xlim(0, 110)
    ax.set_ylim(0, 0.1)
    ax.legend()
    fig.tight_layout()

    return fig

@app.command("generate_report")
def generate_report(path: str):
    print(f"[bold green]Generating report...[/bold green]")
    data = load_analysises(path)
    os.makedirs(os.path.join(path, "figures"), exist_ok=True)
    fig = create_X_testsize_Y_score_figure(data)
    fig.savefig(os.path.join(path, "figures/X_testsize_Y_score.pdf"))
    fig = create_X_testsize_Y_failure_rate_figure(data)
    fig.savefig(os.path.join(path, "figures/X_testsize_Y_failureRate.pdf"))

if __name__ == "__main__":
    app()