import re

from e2e import common


def assert_error(interpreter_bin, path, test_input=None):
    inputs = () if test_input is None else (test_input,)
    result = common.run_file(interpreter_bin, path, inputs)
    assert result.returncode != 0
    assert any(re.search(r"[Ee]rror", line) for line in result.stderr.splitlines())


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
