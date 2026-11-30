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
def test_sample_1(pytestconfig, test_input, expected):
    state, output = common.run_interpreter(pytestconfig.getoption("--interpreter-bin"),
                           ["-f", get_test_path("test01.lang")],
                           [[test_input, 2]])
    assert state == common.ReturnState.OK
    assert int(output[0][1]) == expected

# =============================================================================

# AI generated

@pytest.mark.parametrize("test_input,expected", [
    pytest.param(-7, "-42-7", id="negative"),
    pytest.param(0, "-420", id="zero"),
    pytest.param(123, "-42123", id="positive"),
])
def test_sample_2(pytestconfig, test_input, expected):
    state, output = common.run_interpreter(pytestconfig.getoption("--interpreter-bin"),
                           ["-f", get_test_path("test02.lang")],
                           [[test_input, 2]])
    assert state == common.ReturnState.OK
    assert output[0][1] == expected


# AI generated

@pytest.mark.parametrize("test_input,expected", [
    pytest.param(0, 0, id="empty"),
    pytest.param(1, 0, id="single"),
    pytest.param(3, 8, id="three"),
    pytest.param(6, 70, id="six"),
])
def test_sample_6(pytestconfig, test_input, expected):
    state, output = common.run_interpreter(pytestconfig.getoption("--interpreter-bin"),
                           ["-f", get_test_path("test06.lang")],
                           [[test_input, 2]])
    assert state == common.ReturnState.OK
    assert int(output[0][1]) == expected


# AI generated

@pytest.mark.parametrize("test_input,expected", [
    pytest.param(7, "14-3-2-11", id="positive"),
    pytest.param(0, "14-30-11", id="zero"),
    pytest.param(-7, "14-32-11", id="negative"),
])
def test_sample_7(pytestconfig, test_input, expected):
    state, output = common.run_interpreter(pytestconfig.getoption("--interpreter-bin"),
                           ["-f", get_test_path("test07.lang")],
                           [[test_input, 2]])
    assert state == common.ReturnState.OK
    assert output[0][1] == expected


# AI generated

@pytest.mark.parametrize("left,right,expected", [
    pytest.param(-2, 5, "011010", id="less"),
    pytest.param(0, 0, "100011", id="equal"),
    pytest.param(9, 3, "010101", id="greater"),
])
def test_sample_8(pytestconfig, left, right, expected):
    state, output = common.run_interpreter(pytestconfig.getoption("--interpreter-bin"),
                           ["-f", get_test_path("test08.lang")],
                           [[left, 1], [right, 2]])
    assert state == common.ReturnState.OK
    assert output[1][1] == expected


# AI generated

@pytest.mark.parametrize("rows,width,expected", [
    pytest.param(0, 3, "0", id="skip-outer"),
    pytest.param(3, 0, "0", id="skip-inner"),
    pytest.param(1, 2, "210", id="one-row"),
    pytest.param(3, 2, "6342210", id="three-rows"),
])
def test_sample_9(pytestconfig, rows, width, expected):
    state, output = common.run_interpreter(pytestconfig.getoption("--interpreter-bin"),
                           ["-f", get_test_path("test09.lang")],
                           [[rows, 1], [width, 2]])
    assert state == common.ReturnState.OK
    assert output[1][1] == expected


# AI generated

@pytest.mark.parametrize("first,second,third,expected", [
    pytest.param(8, 3, 2, 2, id="positive"),
    pytest.param(-4, -3, 2, 2, id="negative"),
    pytest.param(0, 3, 2, -6, id="zero"),
])
def test_sample_10(pytestconfig, first, second, third, expected):
    state, output = common.run_interpreter(pytestconfig.getoption("--interpreter-bin"),
                           ["-f", get_test_path("test10.lang")],
                           [[first, 1], [second, 1], [third, 2]])
    assert state == common.ReturnState.OK
    assert int(output[2][1]) == expected


# AI generated

@pytest.mark.parametrize("test_input,expected", [
    pytest.param(0, "Division by zero!", id="zero-divisor"),
])
def test_sample_11(pytestconfig, test_input, expected):
    state, output = common.run_interpreter(pytestconfig.getoption("--interpreter-bin"),
                           ["-f", get_test_path("test11.lang")],
                           [[test_input, 2]])
    assert state == common.ReturnState.OK
    assert output[0][1] == expected
