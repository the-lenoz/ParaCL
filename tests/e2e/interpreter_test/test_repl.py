import pytest


@pytest.mark.parametrize("commands,expected", [
    pytest.param(["print 2 + 3 * 4 - (2 + 3);"], "9", id="arithmetic"),
    pytest.param(["x = 7;", "x = x - 10;", "print x;"], "-3", id="reassignment"),
])
def test_repl(repl, commands, expected):
    for command in commands[:-1]:
        assert repl.send(command) == ""
    assert repl.send(commands[-1]) == expected


def test_repl_multiline_loop(repl):
    assert repl.send("n = 3; total = 0;") == ""
    assert repl.send("while (n > 0) {", continuation=True) == ""
    assert repl.send("total = total + n;", continuation=True) == ""
    assert repl.send("n = n - 1;", continuation=True) == ""
    assert repl.send("}") == ""
    assert repl.send("print total;") == "6"


def test_repl_input(repl):
    assert repl.send("value = ?;", inputs=[12]) == ""
    assert repl.send("print value * 2;") == "24"


@pytest.mark.parametrize("command,inputs,error,next_command,expected", [
    pytest.param("x = ;", [], "stdin:1:5: syntax error, unexpected SEMICOLON (expected valid statement before ';')", "print 4 + 5;", "9", id="missing-expression"),
    pytest.param("print 2 @;", [], "stdin:1:9: Unexpected char: '@'.", "print 9 - 3;", "6", id="unexpected-character"),
    pytest.param("print 10 / 0;", [], "Error: Division by zero", "print 3 * 4;", "12", id="division-by-zero"),
    pytest.param("value = ?;", ["12x"], "Error: Invalid characters", "print 5 + 6;", "11", id="invalid-input"),
    pytest.param("print ? + ?;", [2147483647, 1], "Error: Overflow during addition", "print 6 * 7;", "42", id="add-above-max"),
    pytest.param("print ? + ?;", [-2147483648, -1], "Error: Overflow during addition", "print 6 * 7;", "42", id="add-below-min"),
    pytest.param("print ? - ?;", [2147483647, -1], "Error: Overflow during subtraction", "print 6 * 7;", "42", id="subtract-above-max"),
    pytest.param("print ? - ?;", [-2147483648, 1], "Error: Overflow during subtraction", "print 6 * 7;", "42", id="subtract-below-min"),
    pytest.param("print ? * ?;", [46341, 46341], "Error: Overflow during multiplication", "print 6 * 7;", "42", id="multiply-above-max"),
    pytest.param("print ? * ?;", [-46341, 46341], "Error: Overflow during multiplication", "print 6 * 7;", "42", id="multiply-below-min"),
    pytest.param("print ? * ?;", [-2147483648, -1], "Error: Overflow during multiplication", "print 6 * 7;", "42", id="multiply-min-by-negative-one"),
    pytest.param("print ? / ?;", [-2147483648, -1], "Error: Overflow during division", "print 6 * 7;", "42", id="divide-min-by-negative-one"),
    pytest.param("print ? % ?;", [-2147483648, -1], "Error: Overflow during modulo", "print 6 * 7;", "42", id="modulo-min-by-negative-one"),
    pytest.param("print -?;", [-2147483648], "Error: Overflow during sign change", "print 6 * 7;", "42", id="negate-min"),
])
def test_repl_error(repl, command, inputs, error, next_command, expected):
    assert error in repl.send(command, inputs=inputs).splitlines()
    assert repl.send(next_command) == expected
