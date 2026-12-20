"""Run from any directory with Python 3 and a C++17 compiler."""
from pathlib import Path
import os
import subprocess
import tempfile

root = Path(__file__).resolve().parent
valid = (root / "valid.txt").read_text()
invalid = (root / "invalid.txt").read_text()
cases = [
    ("original proof", valid, 0, "D5 OK\nD6 OK\nD7 OK\nD8 OK\nVALID\n"),
    ("wrong step and dependent step", invalid, 1,
     "D5 OK\nD6 OK\nD7 ERROR\nD8 ERROR\nINVALID\n"),
    ("nonempty final clause", "2 1\n1 2 0\n-1 0\n1 2 1 2 0\n", 1, "D3 OK\nINVALID\n"),
    ("negative pivot", "2 1\n-1 0\n1 0\n1 2 -1 0\n", 0, "D3 OK\nVALID\n"),
    ("self reference", "2 1\n1 0\n-1 0\n1 3 1 0\n", 1, "D3 ERROR\nINVALID\n"),
    ("missing pivot", "2 1\n1 0\n-1 0\n1 2 2 0\n", 1, "D3 ERROR\nINVALID\n"),
    ("extra literal", "2 1\n1 0\n-1 0\n1 2 1 3 0\n", 1, "D3 ERROR\nINVALID\n"),
    ("truncated input", "2 1\n1 0\n-1 0\n1 2 1", 2, ""),
    ("repeated literal", "2 1\n1 1 0\n-1 0\n1 2 1 0\n", 0, "D3 OK\nVALID\n"),
]
with tempfile.TemporaryDirectory() as tmp:
    binary = str(Path(tmp) / "checker")
    subprocess.run([os.getenv("CXX", "c++"), "-std=c++17", "-Wall", "-Wextra",
                    str(root / "resolution.cpp"), "-o", binary], check=True)
    for name, data, code, expected in cases:
        result = subprocess.run([binary], input=data, text=True, capture_output=True, timeout=5)
        if (result.returncode, result.stdout) != (code, expected):
            raise AssertionError(f"{name}: {result!r}")
        print("PASS", name)
