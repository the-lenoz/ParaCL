import pytest

def pytest_addoption(parser):
    parser.addoption(
        "--interpreter-bin",
        action="store",
        help="Path to interpreter binary",
        required = True
    )

@pytest.fixture
def interpreter_bin(pytestconfig):
    return pytestconfig.getoption("--interpreter-bin")


@pytest.fixture
def repl(interpreter_bin):
    from e2e.common import Repl

    session = Repl(interpreter_bin)
    yield session
    session.close()
