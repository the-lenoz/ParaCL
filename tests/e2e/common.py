from pathlib import Path
import pexpect

def get_project_root() -> Path:
    return Path(__file__).absolute().parent

def get_samples_folder() -> Path:
    return get_project_root().absolute() / "test_files/"

from enum import Enum, auto

class ReturnState(Enum):
    OK = auto()
    TIMEOUT = auto()
    UNEXPECTED_EOF = auto()

# this param need for max waiting time
DEFAULT_MAX_TIME = 1

def run_interpreter(bin, argv, input, timeout = DEFAULT_MAX_TIME):
    try:
        child = pexpect.spawn(bin + " " + " ".join(str(x) for x in argv),
                              timeout = timeout, echo=True, encoding='utf-8')

        output = []
        for x in input:
            child.sendline(str(x[0]))
            local_output = []
            for _ in range(x[1]): #expect n lines after stdin
                output_line = child.readline()
                if output_line == "":
                    return ReturnState.UNEXPECTED_EOF, None, None
                output_line = output_line.strip("\r\n")
                local_output.append(output_line)
            output.append(local_output )

    except pexpect.TIMEOUT:
        return ReturnState.TIMEOUT, None

    finally:
        child.close(force=True)
    return ReturnState.OK, output
