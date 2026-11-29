import interpreter_file_mode_test.interpreter_file_mode_test
import common


sample = common.get_samples_folder() / "test01.lang"
out = interpreter_file_mode_test.interpreter_file_mode_test.run_interpreter_file_mode(
    "./build/bin/paracl", ["-f", str(sample)], 12
)
print(f"-f {sample}")
print(out[2])
