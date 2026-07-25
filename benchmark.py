import random
import subprocess
import time
import sys


def generate_large_input(filename="input.txt"):
    mx = 10**9
    n = 2 * 10**5
    # a = [random.randint(1, mx) for _ in range(n)]
    a = [mx for _ in range(n)]

    with open(filename, "w") as f:
        f.write(f"{n} {mx}\n")
        f.write(" ".join(map(str, a)) + "\n")


def benchmark_solution(solution_script="py.py", input_filename="input.txt"):
    print(f"Running '{solution_script}' using Python interpreter...")

    with open(input_filename, "r") as infile:
        start_time = time.perf_counter()

        # result = subprocess.run([sys.executable, solution_script], stdin=infile, capture_output=True, text=True)
        result = subprocess.run(["pypy3", solution_script], stdin=infile, capture_output=True, text=True)

        end_time = time.perf_counter()

    elapsed = end_time - start_time

    if result.stderr:
        print("Error during execution:")
        print(result.stderr)
    else:
        print("Output:")
        print("=" * 50)
        print(result.stdout.strip())
        print("=" * 50)
        print(f"Execution Time: {elapsed:.4f} seconds")


if __name__ == "__main__":
    generate_large_input()
    benchmark_solution()
