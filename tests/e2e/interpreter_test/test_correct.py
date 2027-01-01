import pytest
from e2e import common

def get_test_path(test_name):
    return str((common.get_samples_folder() / test_name).absolute())

# ================================ reference ==================================

@pytest.mark.parametrize("test_input,expected", [
    pytest.param(-3, 1, id="negative"),
    pytest.param(0, 1, id="zero"),
    pytest.param(2, 2, id="two"),
    pytest.param(10, 89, id="ten"),
    pytest.param(20, 10946, id="twenty"),
])
def test_sample_1(interpreter_bin, test_input, expected):
    result = common.run_file(interpreter_bin, get_test_path("test01.lang"), [test_input])
    assert result.returncode == 0
    assert result.stderr == ""
    assert result.stdout == str(expected)

# =============================================================================


@pytest.mark.parametrize("test_input,expected", [
    pytest.param(-7, "-42-7", id="negative"),
    pytest.param(0, "-420", id="zero"),
    pytest.param(123, "-42123", id="positive"),
])
def test_sample_2(interpreter_bin, test_input, expected):
    result = common.run_file(interpreter_bin, get_test_path("test02.lang"), [test_input])
    assert result.returncode == 0
    assert result.stderr == ""
    assert result.stdout == str(expected)



@pytest.mark.parametrize("test_input,expected", [
    pytest.param(0, 0, id="empty"),
    pytest.param(1, 0, id="single"),
    pytest.param(3, 8, id="three"),
    pytest.param(6, 70, id="six"),
])
def test_sample_6(interpreter_bin, test_input, expected):
    result = common.run_file(interpreter_bin, get_test_path("test06.lang"), [test_input])
    assert result.returncode == 0
    assert result.stderr == ""
    assert result.stdout == str(expected)



@pytest.mark.parametrize("test_input,expected", [
    pytest.param(7, "14-3-2-11", id="positive"),
    pytest.param(0, "14-30-11", id="zero"),
    pytest.param(-7, "14-32-11", id="negative"),
])
def test_sample_7(interpreter_bin, test_input, expected):
    result = common.run_file(interpreter_bin, get_test_path("test07.lang"), [test_input])
    assert result.returncode == 0
    assert result.stderr == ""
    assert result.stdout == str(expected)



@pytest.mark.parametrize("left,right,expected", [
    pytest.param(-2, 5, "011010", id="less"),
    pytest.param(0, 0, "100011", id="equal"),
    pytest.param(9, 3, "010101", id="greater"),
])
def test_sample_8(interpreter_bin, left, right, expected):
    result = common.run_file(interpreter_bin, get_test_path("test08.lang"), [left, right])
    assert result.returncode == 0
    assert result.stderr == ""
    assert result.stdout == str(expected)



@pytest.mark.parametrize("rows,width,expected", [
    pytest.param(0, 3, "0", id="skip-outer"),
    pytest.param(3, 0, "0", id="skip-inner"),
    pytest.param(1, 2, "210", id="one-row"),
    pytest.param(3, 2, "6342210", id="three-rows"),
])
def test_sample_9(interpreter_bin, rows, width, expected):
    result = common.run_file(interpreter_bin, get_test_path("test09.lang"), [rows, width])
    assert result.returncode == 0
    assert result.stderr == ""
    assert result.stdout == str(expected)



@pytest.mark.parametrize("first,second,third,expected", [
    pytest.param(8, 3, 2, 2, id="positive"),
    pytest.param(-4, -3, 2, 2, id="negative"),
    pytest.param(0, 3, 2, -6, id="zero"),
])
def test_sample_10(interpreter_bin, first, second, third, expected):
    result = common.run_file(interpreter_bin, get_test_path("test10.lang"), [first, second, third])
    assert result.returncode == 0
    assert result.stderr == ""
    assert result.stdout == str(expected)


@pytest.mark.parametrize("sample,inputs,expected", [
    pytest.param("test17.lang", [2147483646, 1], 2147483647, id="add-to-max"),
    pytest.param("test18.lang", [-2147483647, 1], -2147483648, id="subtract-to-min"),
    pytest.param("test19.lang", [-1073741824, 2], -2147483648, id="multiply-to-min"),
    pytest.param("test19.lang", [46340, 46340], 2147395600, id="square-in-range"),
    pytest.param("test20.lang", [-2147483648, 1], -2147483648, id="divide-min-by-one"),
    pytest.param("test21.lang", [-2147483648, 1], 0, id="modulo-min-by-one"),
    pytest.param("test22.lang", [-2147483647], 2147483647, id="negate-to-max"),
])
def test_sample_arithmetic_limits(interpreter_bin, sample, inputs, expected):
    result = common.run_file(interpreter_bin, get_test_path(sample), inputs)
    assert result.returncode == 0
    assert result.stderr == ""
    assert result.stdout == str(expected)
