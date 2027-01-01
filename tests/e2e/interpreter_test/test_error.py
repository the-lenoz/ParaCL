import pytest

from e2e import common


def assert_error(interpreter_bin, path, test_input=None):
    inputs = () if test_input is None else (test_input,)
    result = common.run_file(interpreter_bin, path, inputs)
    assert result.returncode != 0
    assert result.stderr.strip()


def check_sample(interpreter_bin, sample, test_input=None):
    path = common.get_samples_folder() / sample
    assert path.is_file(), path
    assert_error(interpreter_bin, path, test_input)


def test_sample_11_division_by_zero(interpreter_bin):
    check_sample(interpreter_bin, "test11.lang", "0")


def test_sample_12_missing_expression(interpreter_bin):
    check_sample(interpreter_bin, "test12.lang")


def test_sample_13_missing_semicolon(interpreter_bin):
    check_sample(interpreter_bin, "test13.lang")


def test_sample_14_unexpected_character(interpreter_bin):
    check_sample(interpreter_bin, "test14.lang")


def test_sample_15_invalid_input(interpreter_bin):
    check_sample(interpreter_bin, "test15.lang", "12x")


def test_sample_16_missing_file(interpreter_bin, tmp_path):
    assert_error(interpreter_bin, tmp_path / "test16.lang")


@pytest.mark.parametrize("sample,inputs,operation", [
    pytest.param("test17.lang", [2147483647, 1], "addition", id="add-above-max"),
    pytest.param("test17.lang", [-2147483648, -1], "addition", id="add-below-min"),
    pytest.param("test18.lang", [2147483647, -1], "subtraction", id="subtract-above-max"),
    pytest.param("test18.lang", [-2147483648, 1], "subtraction", id="subtract-below-min"),
    pytest.param("test19.lang", [46341, 46341], "multiplication", id="multiply-above-max"),
    pytest.param("test19.lang", [-46341, 46341], "multiplication", id="multiply-below-min"),
    pytest.param("test19.lang", [-2147483648, -1], "multiplication", id="multiply-min-by-negative-one"),
    pytest.param("test20.lang", [-2147483648, -1], "division", id="divide-min-by-negative-one"),
    pytest.param("test21.lang", [-2147483648, -1], "modulo", id="modulo-min-by-negative-one"),
    pytest.param("test22.lang", [-2147483648], "sign change", id="negate-min"),
])
def test_sample_overflow(interpreter_bin, sample, inputs, operation):
    result = common.run_file(interpreter_bin, common.get_samples_folder() / sample, inputs)
    assert result.returncode == 1
    assert result.stdout == ""
    assert f"Error: Overflow during {operation}" in result.stderr.splitlines()
