from pathlib import Path
import subprocess

import pexpect


def get_samples_folder() -> Path:
    return Path(__file__).resolve().parent / "test_files"


def run_file(binary, path, inputs=()):
    return subprocess.run(
        [str(binary), "-f", str(path)],
        input="".join(f"{value}\n" for value in inputs),
        text=True,
        capture_output=True,
        timeout=5,
        check=False,
    )


class Repl:
    def __init__(self, binary):
        self.child = pexpect.spawn(
            str(binary), ["-q", "-c"], encoding="utf-8", echo=False, timeout=5
        )
        self.broken = False
        self.child.expect_exact(">>> ")

    def send(self, line, *, inputs=(), continuation=False):
        self.child.sendline(line)
        for value in inputs:
            self.child.sendline(str(value))
        try:
            self.child.expect_exact("... " if continuation else ">>> ")
        except (pexpect.TIMEOUT, pexpect.EOF):
            self.broken = True
            raise
        return self.child.before.replace("\r\n", "\n").strip("\n")

    def close(self):
        if self.broken:
            self.child.close(force=True)
            return
        if self.child.isalive():
            self.child.sendeof()
            try:
                self.child.expect(pexpect.EOF)
            finally:
                self.child.close(force=True)
        else:
            self.child.close()
        assert self.child.exitstatus == 0
