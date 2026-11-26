# Implementation

Submit `game_of_life.hpp`, which defines the four required functions.

The map has a one-cell dead border. Live cells are stored as linear indices.
Each tick marks the old live cells with value 16 in a byte workspace, then
adds their eight neighbor contributions. A list records every touched index
exactly once. Values 3, 18, and 19 identify births and survivors; border cells
are discarded. All touched workspace entries are reset before returning.
Thus updates are simultaneous and cells outside the finite map remain dead.

For L live cells, a tick takes O(L) time and visits at most 9L candidates.
Initialization takes O(rows * columns + input length + initial population).
Memory is O(rows * columns + maximum population), with one byte per padded
grid cell and integer vectors for live cells and candidates. Population queries
take O(1) time. Printing sorts the live indices in O(L log L) time and emits
only runs through the last live cell, merging empty rows into counted `$` runs.

# Local verification

```sh
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests/check.cpp -o /tmp/life-check
/tmp/life-check
g++ -std=c++17 -O1 -g -fsanitize=address,undefined tests/check.cpp -o /tmp/life-sanitize
/tmp/life-sanitize
g++ -std=c++17 -O2 tests/driver.cpp -o /tmp/life-driver
python3 tests/provided.py
```

The randomized test compares 30,000 generations with an independent dense
simulation and checks population counts and RLE round trips. It includes narrow
grids and finite boundaries. The supplied-test checker compares decoded cell
sets, dimensions, generation numbers, and populations with the attachment's
answers. The driver accepts an extra argument to skip intermediate printing
for pressure measurements.

The supplied submission client was missing its `submit_code` implementation;
the repaired method uses the existing problem submission endpoint and records
the returned submission ID.

# Judge result

- Submission: 879629 (first attempt)
- Result: Accepted, 100/100
- Basic: 50/50; Pressure: 50/50
- All five test points reported a compression length ratio of 1.00.
- Reported total time: 483 ms; peak memory: 170,614,784 bytes.
- Local supplied pressure runs completed in 0.469, 0.388, and 0.168 seconds.
