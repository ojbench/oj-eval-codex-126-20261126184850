"""Compare decoded maps with the supplied visualization answers."""
import pathlib
import re
import subprocess


def decode(pattern):
    cells = set()
    x = y = 0
    for count, symbol in re.findall(r"(\d*)([bo$!])", pattern):
        count = int(count or 1)
        if symbol == "o":
            cells.update((y, col) for col in range(x, x + count))
            x += count
        elif symbol == "b":
            x += count
        elif symbol == "$":
            y += count
            x = 0
        else:
            break
    return cells


directory = pathlib.Path('/workspace/data/126/down/testcases/visualize_tests')
for source in sorted(directory.glob('*.in')):
    result = subprocess.run(['/tmp/life-driver'], input=source.read_text(),
                            text=True, capture_output=True, check=True)
    actual = result.stdout.splitlines()
    expected = source.with_suffix('.ans').read_text().splitlines()
    assert len(actual) == len(expected), source
    for index, (got, want) in enumerate(zip(actual, expected)):
        assert (decode(got) == decode(want) if index % 3 == 1 else
                got.split() == want.split()), (source, index)
    print(f'{source.name}: passed {len(actual) // 3} frames')
