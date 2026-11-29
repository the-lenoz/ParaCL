import pexpect
from enum import Enum, auto


class ReturnState(Enum):
    OK = auto()
    TIMEOUT = auto()

# this param need for max waiting time
DEFAULT_MAX_TIME = 1

def run_interpreter_file_mode(bin, argv, input, timeout = DEFAULT_MAX_TIME):
    try:
        child = pexpect.spawn(bin + " " + " ".join(str(x) for x in argv),
                              timeout = timeout, echo=True, encoding='utf-8')
        child.sendline(str(input))
        output = child.read()
        child.close()

        return ReturnState.OK, child.exitstatus, output

    except pexpect.TIMEOUT:
        return ReturnState.TIMEOUT, None, None
