import subprocess
import pytest

"""
Takes binary file of executor, file, and cin input in order

Returns a list with this order
    [stdout, stderr, return_code]
"""
def run_interpreter(bin, argv, cin):
    return_value = [None, None, 0]
    try:
        subprocess.run([bin].extend(argv),
                        stdout=subprocess.PIPE,
                        stdin=subprocess.PIPE,
                        Text=True,
                        check=True)

        for test_in in cin:
            
    except subprocess.CalledProcessError as e:
        return_value[2] = e.returncode

