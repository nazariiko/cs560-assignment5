import os
import subprocess
import sys

BINARY_NAME = './interpreter' if os.name != 'nt' else 'interpreter.exe'


def run_interpreter(input_lines):
  process = subprocess.Popen(
    [BINARY_NAME],
    stdin=subprocess.PIPE,
    stdout=subprocess.PIPE,
    stderr=subprocess.PIPE,
    text=True,
  )
  input_data = "\n".join(input_lines) + "\nexit\n"
  stdout, stderr = process.communicate(input_data)
  return stdout.strip(), stderr.strip()


TESTS = [
  {
    "name": "Arithmetic: + - * /",
    "input": ["5 + 3 * 2", "10 / 4", "10 - 2 - 3", "5 - -3"],
    "expected": "11\n2.5\n5\n8",
  },
  {
    "name": "Built-in functions: pow, abs, max, min",
    "input": ["pow(2, 4)", "abs(-5)", "max(5, 2)", "min(3, 4)"],
    "expected": "16\n5\n5\n3",
  },
  {
    "name": "Combined and nested expressions",
    "input": ["max(min(3 * 2, 2), 2)"],
    "expected": "2",
  },
  {
    "name": "Variables (var) with reuse",
    "input": ["var a = max(min(3 * 2, 2), 2)", "a + 3"],
    "expected": "5",
  },
  {
    "name": "Variables are immutable (var cannot be reassigned)",
    "input": ["var x = 1", "var x = 2"],
    "expected": "Error: Variable 'x' is already defined and cannot be reassigned",
  },
  {
    "name": "User-defined functions (def) [bonus]",
    "input": ["def myfunc(a, b) { min(a, b) + max(a, b) }", "myfunc(3, 4)"],
    "expected": "7",
  },
  {
    "name": "Higher-order integral(f, a, b) [bonus]",
    "input": ["def line(x) { 2 * x }", "integral(line, 0, 3)"],
    "expected": "9",
  },
  {
    "name": "Full PDF walkthrough example",
    "input": [
      "5 + 3 * 2",
      "max(5, 2)",
      "min(3, 4)",
      "max(min(3 * 2, 2), 2)",
      "var a = max(min(3 * 2, 2), 2)",
      "a + 3",
      "def myfunc(a, b) { min(a, b) + max(a, b) }",
      "myfunc(3, 4)",
    ],
    "expected": "11\n5\n3\n2\n5\n7",
  },
  {
    "name": "Error: division by zero",
    "input": ["5 / 0"],
    "expected": "Error: Division by zero",
  },
  {
    "name": "Error: undefined variable",
    "input": ["x + 1"],
    "expected": "Error: Undefined variable: 'x'",
  },
  {
    "name": "Error: unknown function",
    "input": ["foo(1, 2)"],
    "expected": "Error: Unknown function: 'foo'",
  },
  {
    "name": "Error: wrong argument count (built-in)",
    "input": ["pow(2)"],
    "expected": "Error: Function 'pow' expects 2 argument(s), got 1",
  },
  {
    "name": "Error: wrong argument count (user-defined)",
    "input": ["def f(a, b) { a + b }", "f(1)"],
    "expected": "Error: Function 'f' expects 2 argument(s), got 1",
  },
  {
    "name": "Error: trailing garbage tokens",
    "input": ["5 + 3 abc"],
    "expected": "Error: Unexpected token: 'abc'",
  },
  {
    "name": "REPL recovers after an error (state is not corrupted)",
    "input": ["var y = 10", "y / 0", "y + 5"],
    "expected": "Error: Division by zero\n15",
  },
]


def run_tests():
  if not os.path.exists(BINARY_NAME):
    print(f"Binary '{BINARY_NAME}' not found. Build it first with:")
    print("  g++ -std=c++17 -O2 -Wall main.cpp -o interpreter")
    sys.exit(1)

  passed = 0
  failed = 0

  for test in TESTS:
    stdout, stderr = run_interpreter(test["input"])

    if stderr:
      print(f"Test FAILED: {test['name']}")
      print(f"  Unexpected stderr:\n{stderr}")
      failed += 1
    elif stdout != test["expected"]:
      print(f"Test FAILED: {test['name']}")
      print(f"  Input:\n    " + "\n    ".join(test["input"]))
      print(f"  Expected:\n{test['expected']}")
      print(f"  Got:\n{stdout}")
      failed += 1
    else:
      print(f"Test passed: {test['name']}")
      passed += 1

  print(f"\n{passed}/{passed + failed} tests passed")
  if failed > 0:
    sys.exit(1)


if __name__ == "__main__":
  run_tests()
