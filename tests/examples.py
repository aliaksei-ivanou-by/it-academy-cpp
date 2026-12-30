"""Run each executable in an isolated directory and check its observable behavior."""
from pathlib import Path
import random
import re
import subprocess
import sys
import tempfile


def check(condition, detail):
    if not condition:
        raise AssertionError(detail)


def run(data="", *args, failure=False):
    result = subprocess.run([executable, *args], input=data, text=True,
                            capture_output=True, timeout=8, cwd=folder)
    check(result.returncode == (1 if failure else 0), result)
    check(bool(result.stderr) == failure, result)
    check("Sanitizer" not in result.stderr and "runtime error:" not in result.stderr, result)
    return result.stdout


def check_generator(path):
    for invalid in ("", "word", "4.5", "-1", "999999999999999999999"):
        run(invalid, failure=True)
        check(not path.exists(), "Invalid input created a file")
    for count in (0, 1, 2000):
        run(str(count))
        data = path.read_bytes()
        check(len(data) == 5 * count, len(data))
        if count:
            check(re.fullmatch(rb"\d{4}( \d{4})*\n", data), "Malformed records")
        run("2", failure=True)
        check(path.read_bytes() == data, "Generator overwrote existing data")
        path.unlink()


def check_sorter(path):
    run(failure=True)
    check(not path.exists(), "Sorter created missing file")
    for invalid in (b"123", b"0012 12345", b"0001  0002", b"1234\n1234",
                    b"9999 0000 12xx", b"1234\x00", b"1234\r", b" 0000"):
        path.write_bytes(invalid)
        run(failure=True)
        check(path.read_bytes() == invalid, "Modified invalid input")
    rng = random.Random(2018)
    for values, suffix in [([], b""), ([], b"\n"), ([7], b""),
                           ([9999, 0, 9, 0, 500], b" \r\n"),
                           ([8765, 23], b" "), ([2, 1], b"\r\n"),
                           ([rng.randrange(10000) for _ in range(50000)], b"\n")]:
        def encode(numbers):
            return " ".join(f"{n:04d}" for n in numbers).encode() + suffix

        path.write_bytes(encode(values))
        for _ in range(2):
            run()
            check(path.read_bytes() == encode(sorted(values)), "Wrong sorted records")


def examples():
    if name == "message_demo":
        check(run() == "123 Our First\nProgram\n", name)
    elif name == "fibonacci":
        check(run().split() == "0 1 1 2 3 5 8 13 21 34".split(), name)
    elif name == "numbers":
        for args, expected in [((), range(16)), (("even",), range(0, 16, 2)),
                               (("odd",), range(1, 16, 2)), (("seven",), [0, 7, 14])]:
            check(run("16", *args).split() == list(map(str, expected)), args)
        check(run("0") == "", name)
        run("9", "other", failure=True)
        run("-1", failure=True)
    elif name == "primes":
        for limit, expected in [(0, ""), (1, ""), (2, "2"), (11, "2 3 5 7 11"),
                                (25, "2 3 5 7 11 13 17 19 23")]:
            check(run(str(limit)).split() == expected.split(), limit)
        run("abc", failure=True)
        run("2x", failure=True)
        run("-1", failure=True)
    elif name in ("sort_inline", "sort_split"):
        for size in (0, 1, 2, 19, 1100):
            before, after = run(str(size)).splitlines()
            values = list(map(int, before.removeprefix("Unsorted:").split()))
            result = list(map(int, after.removeprefix("Sorted:").split()))
            check(len(values) == size and result == sorted(values), size)
        for invalid in ("", "-1", "10001", "oops", "1 2"):
            run(invalid, failure=True)
    elif name in ("array_copy", "array_assign"):
        check(run() == "Original: 1 6 11 16 21\nCopy: 1 2 3 4 5\n", name)
    elif name == "areas":
        check(run() == "Square: 18\nRectangle: 24\n", name)
    elif name in ("stack_int", "stack_template"):
        values = "10 20 30 40" if name == "stack_int" else "10 20 30.2 40"
        check(run() == f"Source: {values}\nAssigned: {values}\nCopy: 1 2 3 4\n", name)
    elif name == "generate_file":
        check_generator(Path(folder) / "array.txt")
    elif name == "sort_file":
        check_sorter(Path(folder) / "array.txt")
    else:
        raise ValueError(name)


if __name__ == "__main__":
    _, name, executable = sys.argv
    with tempfile.TemporaryDirectory() as folder:
        examples()
