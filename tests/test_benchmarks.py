"""Compile and run all four methods; verify actual parallel results."""
import pathlib
import re
import subprocess
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]

class ParallelBenchmarkTests(unittest.TestCase):
    def test_all_methods(self):
        with tempfile.TemporaryDirectory() as tmp:
            outputs = {}
            for name in ("serial_compute", "fork_files", "fork_shared_memory", "pthread_compute"):
                exe = pathlib.Path(tmp) / name
                subprocess.run(["gcc", "-O0", "-Wall", "-Wextra", str(ROOT / (name + ".c")), "-o", str(exe), "-lm", "-pthread", "-lrt"], check=True)
                result = subprocess.run([str(exe)], cwd=tmp, check=True, capture_output=True, text=True, timeout=60).stdout
                matches = re.findall(r"Result\[\d+\] = ([^\s]+)", result)
                self.assertEqual(len(matches), 5, name)
                outputs[name] = matches
                if name != "serial_compute":
                    self.assertIn("Mismatched elements: 0", result, name)
                    self.assertIn("Verification: PASSED", result, name)
            for name, values in outputs.items():
                self.assertEqual(values, outputs["serial_compute"], name)

if __name__ == "__main__":
    unittest.main()
