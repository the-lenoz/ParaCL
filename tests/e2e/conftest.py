import pytest

def pytest_addoption(parser):
    parser.addoption(
        "--interpreter-bin",
        action="store",
        help="Path to interpreter binary",
        required = True
    )


