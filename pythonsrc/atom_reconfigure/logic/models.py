from pydantic import BaseModel
from enum import Enum


class AlgorithmChoice(str, Enum):
    TETRIS = "tetris"
    PROPOSED_ARBITRARY_RECONFIGURATION = "proposed_arbitrary_reconfiguration"
    PROPOSED_GRID_RECONFIGURATION = "proposed_grid_reconfiguration"


class ProblemType(str, Enum):
    ARBITRARY_RECONFIGURATION = "arbitrary_reconfiguration"
    GRID_RECONFIGURATION = "grid_reconfiguration"


class TestcaseGenerationSeed(BaseModel):
    h: int
    w: int
    seed: int
    number_of_testcases: int
    problem_type: ProblemType


class Config(BaseModel):
    log_path: str
    analysis_path: str
    testcase: TestcaseGenerationSeed
    algorithm: AlgorithmChoice
    validate_solution: bool = True


class SingleEvaluation(BaseModel):
    is_successful: bool
    number_of_captures: int
    movement_distance_linear: int
    movement_distance_squared: float


class Analysis(BaseModel):
    success: bool
    elapsed_wall_time_seconds: float
    elapsed_cpu_time_seconds: float
    scores_per_instance: list[SingleEvaluation]


class ExperimentFile(BaseModel):
    name: str
    config: Config
    analysis: Analysis
