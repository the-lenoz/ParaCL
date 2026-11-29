from pathlib import Path

def get_project_root() -> Path:
    return Path(__file__).absolute().parent

def get_samples_folder() -> Path:
    return get_project_root().absolute() / "test_files/"