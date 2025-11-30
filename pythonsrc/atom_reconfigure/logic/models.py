from pydantic import BaseModel
from enum import Enum


class AlgorithmChoice(str, Enum):
    GRID_TETRIS = "grid_tetris"
    ARBITRARY_TETRIS = "arbitrary_tetris"
    HUNGARIAN = "hungarian"
    PROPOSED_ARBITRARY_RECONFIGURATION = "proposed_arbitrary_reconfiguration"
    PROPOSED_GRID_RECONFIGURATION = "proposed_grid_reconfiguration"
    PROPOSED_PART_ROWWISE_ONLY = "proposed_part_rowwise_only"
    TETRIS_ROWWISE_ONLY = "tetris_rowwise_only"


class ProblemType(str, Enum):
    ARBITRARY_RECONFIGURATION = "arbitrary_reconfiguration"
    GRID_RECONFIGURATION = "grid_reconfiguration"
    PART_RANDOM_ROWWISE_RECONFIGURATION = "part_random_rowwise_reconfiguration"
    PART_GATHER_ROWWISE_RECONFIGURATION = "part_gather_rowwise_reconfiguration"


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
    avg_moved_atoms: float
    avg_moved_distance: float
    avg_moved_count_per_atom: float

class ExperimentResultRow(BaseModel):
    algorithm: AlgorithmChoice
    problem_type: ProblemType
    problem_size_h: int
    problem_size_w: int
    validate_solution: bool
    elapsed_wall_time_seconds: float
    elapsed_cpu_time_seconds: float
    is_successful: bool
    number_of_captures: int
    movement_distance_linear: int
    movement_distance_squared: float
    avg_moved_atoms: float
    avg_moved_distance: float
    avg_moved_count_per_atom: float


class Analysis(BaseModel):
    success: bool
    elapsed_wall_time_seconds: float
    elapsed_cpu_time_seconds: float
    scores_per_instance: list[SingleEvaluation]


class ExperimentFile(BaseModel):
    name: str
    config: Config
    analysis: Analysis
