# AI generated
import pytest
from e2e import common

@pytest.mark.parametrize("test_input,expected", [
    pytest.param([["print 2 + 3 * 4 - (2 + 3);", 3]], "9", id="arithmetic"),
    pytest.param(
        [["x = 7;", 2], ["x = x - 10;", 2], ["print x;", 3]],
        "-3",
        id="reassignment",
    ),
    pytest.param(
        [
            ["n = 3; total = 0;", 2],
            ["while (n > 0) {", 2],
            ["total = total + n;", 2],
            ["n = n - 1;", 2],
            ["}", 2],
            ["print total;", 3],
        ],
        "6",
        id="multiline-loop",
    ),
    pytest.param(
        [["value = ?;", 2], ["12", 1], ["print value * 2;", 3]],
        "24",
        id="input",
    ),
])
def test_repl(pytestconfig, test_input, expected):
    state, output = common.run_interpreter(pytestconfig.getoption("--interpreter-bin"),
                           ["-q", "-c"],
                           test_input)
    assert state == common.ReturnState.OK
    assert output[-1][-1] == expected


# AI generated
@pytest.mark.parametrize("test_input,error,expected", [
    pytest.param(
        [["x = ;", 3], ["print 4 + 5;", 3]],
        "expected valid statement before ';'",
        "9",
        id="missing-expression",
    ),
    pytest.param(
        [["print 2 @;", 4], ["print 9 - 3;", 3]],
        "Unexpected char: '@'.",
        "6",
        id="unexpected-character",
    ),
    pytest.param(
        [["print 10 / 0;", 5], ["print 3 * 4;", 2]],
        "Division by zero!",
        "12",
        id="division-by-zero",
    ),
    pytest.param(
        [["value = ?;", 2], ["12x", 4], ["print 5 + 6;", 3]],
        "Incorrect input format!",
        "11",
        id="invalid-input",
    ),
])
def test_repl_error(pytestconfig, test_input, error, expected):
    state, output = common.run_interpreter(pytestconfig.getoption("--interpreter-bin"),
                           ["-q", "-c"],
                           test_input)
    assert state == common.ReturnState.OK
    assert error in output[-2]
    assert output[-1][-1] == expected
