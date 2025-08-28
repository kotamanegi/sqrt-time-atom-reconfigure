"""
Atom Reconfigure Package

This package provides functionality for running atom reconfiguration experiments
and generating analysis reports.
"""

__version__ = "0.1.0"

# Import from logic module for backward compatibility and clean API
from .logic.models import Config, TestcaseGenerationSeed, SingleEvaluation, Analysis, ExperimentFile
from .logic.data_loader import load_analysises, calculate_average_score
from .logic.experiment_runner import build_project, run_experiment, create_configures

__all__ = [
    # Models
    "Config",
    "TestcaseGenerationSeed",
    "SingleEvaluation",
    "Analysis",
    "ExperimentFile",
    
    # Data loading
    "load_analysises",
    "calculate_average_score",
    
    # Experiment running
    "build_project",
    "run_experiment", 
    "create_configures",
]