import math
import os
import subprocess
from rich import print
from .models import Config, TestcaseGenerationSeed, AlgorithmChoice, ProblemType
import json

def build_project():
    """プロジェクトをビルドする"""
    print(f"[bold green]Building project...[/bold green]")
    subprocess.run("make build", shell=True)


def run_experiment(path: str):
    """指定されたパスで実験を実行する"""
    build_project()
    print(f"[bold green]Running experiments at {path}... [/bold green]")
    for pathname, dirnames, filenames in os.walk(path):
        dirnames.sort()
        for filename in filenames:
            if filename != "config.json":
                continue
            checkpath = os.path.join(pathname, "status.json")
            if os.path.exists(checkpath):
                print("[blue]> Experiment already completed for this configuration. Skipping.[/blue]")
                continue
            filepath = os.path.join(pathname, filename)
            print("[yellow]> Running experiment on file: " + filepath + "[/yellow]")
            proc = subprocess.run(f"./build/entrypoint {filepath}", shell=True)
            if proc.returncode != 0:
                print("[bold red]Error running experiment![/bold red]")
                print("[bold red]Exiting...[/bold red]")
                return
            print("[green]Experiment completed successfully![/green]")
            with open(checkpath, "w") as f:
                lscpu_result = subprocess.run("lscpu", shell=True, capture_output=True, text=True)
                f.write(json.dumps({
                    "status": "done",
                    "lscpu": lscpu_result.stdout
                }))
                f.close()
            print("[green]Marked experiment as completed.[/green]")



def create_configures(path: str):
    """実験設定ファイルを作成する"""
    print(f"[bold green]Creating configures...[/bold green]")

    # Grid Reconfiguration
    number_of_atoms = [50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000, 50000, 100000, 200000]
    probability = [0.5]
    testcaselist = []
    for atom_count in number_of_atoms:
        for p in probability:
            expected_l = math.sqrt(atom_count * 2)
            testcase = TestcaseGenerationSeed(
                # 近い値を使うため、整数に変換
                h=int(expected_l), 
                w=int(expected_l), 
                p=p,
                number_of_testcases=10000,
                seed=998244353,
                problem_type=ProblemType.GRID_RECONFIGURATION
            )
            testcaselist.append(testcase)

    # アルゴリズム名をAlgorithmChoice enumに合わせる
    # Grid Reconfiguration
    algorithms = [AlgorithmChoice.GRID_TETRIS, AlgorithmChoice.PROPOSED_GRID_RECONFIGURATION, AlgorithmChoice.PROPOSED_ARBITRARY_RECONFIGURATION, AlgorithmChoice.HUNGARIAN, AlgorithmChoice.PROPOSED_GRID_WITHOUT_PEEPHOLE_RECONFIGURATION]  # [AlgorithmChoice.TETRIS, など他のアルゴリズムも追加可能]
    for algorithm in algorithms:
        for testcase in testcaselist:
            if algorithm == AlgorithmChoice.HUNGARIAN and testcase.h >= 50:
                # Hungarian法は大きなケースでは計算量が多すぎるためスキップ
                continue
    
            new_path = os.path.join(path, f"{str(testcase.h).zfill(6)}_grid_{algorithm.value}_p_{testcase.p}_{testcase.h}_{testcase.w}")
            config = Config(
                log_path=os.path.join(new_path, "log.json"),
                analysis_path=os.path.join(new_path, "analysis.json"),
                testcase=testcase,
                algorithm=algorithm,
                validate_solution=testcase.h < 100,  # 小さいケースでは検証する
            )
            os.makedirs(new_path, exist_ok=True)
            with open(new_path + "/config.json", "w") as f:
                f.write(config.model_dump_json())
    
    
    # Grid Reconfiguration
    number_of_atoms = [50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000, 50000, 100000, 200000]
    probability = [0.5]
    testcaselist = []
    for atom_count in number_of_atoms:
        for p in probability:
            expected_l = math.sqrt(atom_count * 2)
            testcase = TestcaseGenerationSeed(
                # 近い値を使うため、整数に変換
                h=int(expected_l), 
                w=int(expected_l), 
                p=p,
                number_of_testcases=10000,
                seed=998244353,
                problem_type=ProblemType.ARBITRARY_RECONFIGURATION
            )
            testcaselist.append(testcase)

    # Arbitrary Reconfiguration
    algorithms = [AlgorithmChoice.PROPOSED_ARBITRARY_RECONFIGURATION, AlgorithmChoice.ARBITRARY_TETRIS, AlgorithmChoice.HUNGARIAN]
    for algorithm in algorithms:
        for testcase in testcaselist:
            if algorithm == AlgorithmChoice.HUNGARIAN and testcase.h >= 50:
                # Hungarian法は大きなケースでは計算量が多すぎるためスキップ
                continue
            new_path = os.path.join(path, f"{str(testcase.h).zfill(6)}_arbitrary_{algorithm.value}_p_{testcase.p}_{testcase.h}_{testcase.w}")
            config = Config(
                log_path=os.path.join(new_path, "log.json"),
                analysis_path=os.path.join(new_path, "analysis.json"),
                testcase=testcase,
                algorithm=algorithm,
                validate_solution=testcase.h < 100,
            )
            os.makedirs(new_path, exist_ok=True)
            with open(new_path + "/config.json", "w") as f:
                f.write(config.model_dump_json())
    


    testcaselist = []
    for atom_count in number_of_atoms:
        expected_l = math.sqrt(atom_count * 2)
        testcase = TestcaseGenerationSeed(
            h=int(expected_l), 
            w=int(expected_l), 
            p=0.5,
            number_of_testcases=10000, 
            seed=998244353,
            problem_type=ProblemType.PART_RANDOM_ROWWISE_RECONFIGURATION
        )
        testcaselist.append(testcase)

    # Row-wise Reconfiguration only
    algorithms = [AlgorithmChoice.PROPOSED_PART_ROWWISE_ONLY, AlgorithmChoice.TETRIS_ROWWISE_ONLY]
    for algorithm in algorithms:
        for testcase in testcaselist:
            new_path = os.path.join(path, f"{str(testcase.h).zfill(6)}_random_rowwise_{algorithm.value}_p_{testcase.p}_{testcase.h}_{testcase.w}")
            config = Config(
                log_path=os.path.join(new_path, "log.json"),
                analysis_path=os.path.join(new_path, "analysis.json"),
                testcase=testcase,
                algorithm=algorithm,
                validate_solution=testcase.h < 100,
            )
            os.makedirs(new_path, exist_ok=True)
            with open(new_path + "/config.json", "w") as f:
                f.write(config.model_dump_json())
    
    testcaselist = []
    for atom_count in number_of_atoms:
        expected_l = math.sqrt(atom_count * 2)
        testcase = TestcaseGenerationSeed(
            h=int(expected_l), 
            w=int(expected_l), 
            p=0.5,
            number_of_testcases=10000, 
            seed=998244353,
            problem_type=ProblemType.PART_GATHER_ROWWISE_RECONFIGURATION
        )
        testcaselist.append(testcase)
    
    # gather Reconfiguration only
    algorithms = [AlgorithmChoice.PROPOSED_PART_ROWWISE_ONLY, AlgorithmChoice.TETRIS_ROWWISE_ONLY]
    for algorithm in algorithms:
        for testcase in testcaselist:
            new_path = os.path.join(path, f"{str(testcase.h).zfill(6)}_gather_rowwise_{algorithm.value}_p_{testcase.p}_{testcase.h}_{testcase.w}")
            config = Config(
                log_path=os.path.join(new_path, "log.json"),
                analysis_path=os.path.join(new_path, "analysis.json"),
                testcase=testcase,
                algorithm=algorithm,
                validate_solution=testcase.h < 100,
            )
            os.makedirs(new_path, exist_ok=True)
            with open(new_path + "/config.json", "w") as f:
                f.write(config.model_dump_json())