import typer

from .logic.experiment_runner import build_project, run_experiment, create_configures
from .logic.figure_creator import generate_graphs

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
    generate_graphs(path)
    


if __name__ == "__main__":
    app()
