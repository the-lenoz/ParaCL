# AI generated
import re

from e2e import common


def assert_error(pytestconfig, path, test_input=""):
    state, output = common.run_interpreter(
        pytestconfig.getoption("--interpreter-bin"),
        ["-f", str(path)],
        [[test_input, 2]],
    )
    assert state == common.ReturnState.OK
    assert any(re.search(r"[Ee]rror", line) for line in output[0])


def check_sample(pytestconfig, sample, test_input=""):
    path = common.get_samples_folder() / sample
    assert path.is_file(), path
    assert_error(pytestconfig, path, test_input)


def test_sample_11_division_by_zero(pytestconfig):
    check_sample(pytestconfig, "test11.lang", "0")


def test_sample_12_missing_expression(pytestconfig):
    check_sample(pytestconfig, "test12.lang")


def test_sample_13_missing_semicolon(pytestconfig):
    check_sample(pytestconfig, "test13.lang")


def test_sample_14_unexpected_character(pytestconfig):
    check_sample(pytestconfig, "test14.lang")


def test_sample_15_invalid_input(pytestconfig):
    check_sample(pytestconfig, "test15.lang", "12x")


def test_sample_16_missing_file(pytestconfig, tmp_path):
    assert_error(pytestconfig, tmp_path / "test16.lang")
