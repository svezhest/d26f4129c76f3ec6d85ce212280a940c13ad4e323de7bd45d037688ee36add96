"""
Simulator for the Bugs FSM.
"""


def parse(s, pos=0):
    if pos >= len(s):
        return None, pos
    ch = s[pos]
    if ch == '+':
        return ('+',), pos + 1
    elif ch == '-':
        return ('-',), pos + 1
    elif ch in 'NFS[]':
        return (ch, int(s[pos + 1])), pos + 2
    elif ch in ('M', 'C'):
        d = int(s[pos + 1])
        pos += 2
        assert s[pos] == '{', f"Expected {{ at pos {pos} in '{s}'"
        pos += 1
        yes, pos = parse(s, pos)
        assert s[pos] == '}', f"Expected }} at pos {pos} in '{s}'"
        pos += 1
        assert s[pos] == '{', f"Expected {{ at pos {pos} in '{s}'"
        pos += 1
        no, pos = parse(s, pos)
        assert s[pos] == '}', f"Expected }} at pos {pos} in '{s}'"
        pos += 1
        return (ch, d, yes, no), pos
    elif ch == '?':
        pred = s[pos + 1]
        pos += 2
        assert s[pos] == '{'
        pos += 1
        yes, pos = parse(s, pos)
        assert s[pos] == '}'
        pos += 1
        assert s[pos] == '{'
        pos += 1
        no, pos = parse(s, pos)
        assert s[pos] == '}'
        pos += 1
        return ('?' + pred, yes, no), pos
    else:
        raise ValueError(f"Unexpected char '{ch}' at pos {pos} in '{s}'")


def validate_fsm(lines):
    trees = []
    for i, line in enumerate(lines):
        line = line.strip()
        tree, pos = parse(line, 0)
        if pos != len(line):
            raise ValueError(f"State {i}: remainder '{line[pos:]}'")
        trees.append(tree)
    return trees


def run_fsm(trees, grid, bug_r, bug_c, bug_dir, target_r, target_c, max_steps=1000000, trace=False):
    n = len(grid)
    m = len(grid[0])
    dr = [-1, 0, 1, 0]
    dc = [0, 1, 0, -1]

    saved_r, saved_c = bug_r, bug_c
    saved_dir = bug_dir
    saved_dist = abs(bug_r - target_r) + abs(bug_c - target_c)

    state = 0
    steps = 0

    def manhattan(r, c):
        return abs(r - target_r) + abs(c - target_c)

    def can_move_dir(r, c, d):
        nr = r + dr[d]
        nc = c + dc[d]
        return 0 <= nr < n and 0 <= nc < m and grid[nr][nc] == 0

    def is_cool_dir(r, c, d):
        # Per problem: "the move can be cool even if it is impossible" —
        # Cx is judged purely on Manhattan-decrease, regardless of walls/bounds.
        nr = r + dr[d]
        nc = c + dc[d]
        return manhattan(nr, nc) < manhattan(r, c)

    def eval_tree(tree):
        nonlocal state, bug_r, bug_c, bug_dir, saved_r, saved_c, saved_dir, saved_dist
        op = tree[0]
        if op == '+': return '+'
        elif op == '-': return '-'
        elif op == 'N': state = tree[1]; return 'N'
        elif op == 'F':
            if not can_move_dir(bug_r, bug_c, bug_dir): return 'CRASH'
            bug_r += dr[bug_dir]; bug_c += dc[bug_dir]; state = tree[1]; return 'F'
        elif op == 'S':
            saved_r, saved_c = bug_r, bug_c; saved_dir = bug_dir; saved_dist = manhattan(bug_r, bug_c); state = tree[1]; return 'S'
        elif op == '[': bug_dir = (bug_dir + 3) % 4; state = tree[1]; return '['
        elif op == ']': bug_dir = (bug_dir + 1) % 4; state = tree[1]; return ']'
        elif op == 'M':
            d = tree[1]; actual_d = (bug_dir + d) % 4
            return eval_tree(tree[2]) if can_move_dir(bug_r, bug_c, actual_d) else eval_tree(tree[3])
        elif op == 'C':
            d = tree[1]; actual_d = (bug_dir + d) % 4
            return eval_tree(tree[2]) if is_cool_dir(bug_r, bug_c, actual_d) else eval_tree(tree[3])
        elif op == '?T':
            return eval_tree(tree[1]) if (bug_r == target_r and bug_c == target_c) else eval_tree(tree[2])
        elif op == '?S':
            return eval_tree(tree[1]) if (bug_r == saved_r and bug_c == saved_c and bug_dir == saved_dir) else eval_tree(tree[2])
        elif op == '?B':
            return eval_tree(tree[1]) if manhattan(bug_r, bug_c) < saved_dist else eval_tree(tree[2])
        raise ValueError(f"Unknown op: {op}")

    dir_names = ['up', 'right', 'down', 'left']

    while steps < max_steps:
        if trace and steps < 50:
            print(f"  Step {steps}: pos=({bug_r},{bug_c}) dir={dir_names[bug_dir]} state={state}")

        tree = trees[state]
        result = eval_tree(tree)

        if trace and steps < 50:
            print(f"    -> {result}")

        if result == '+':
            return '+' if (bug_r == target_r and bug_c == target_c) else 'WRONG+'
        elif result == '-':
            return '-'
        elif result == 'CRASH':
            if trace:
                print(f"  CRASH at step {steps}: pos=({bug_r},{bug_c}) dir={dir_names[bug_dir]}")
            return 'CRASH'
        steps += 1

    return 'TL'


def make_grid(strings):
    """Create grid from list of strings. '.' = empty, '#' = obstacle."""
    grid = []
    for s in strings:
        grid.append([1 if c == '#' else 0 for c in s])
    return grid


if __name__ == "__main__":
    fsm_lines = [
        "?T{+}{C0{F0}{C1{]0}{C3{[0}{S1}}}}",
        "?T{+}{?B{N0}{?S{N2}{M0{F0}{[1}}}}",
        "?T{+}{?B{N0}{?S{N3}{M0{F0}{]2}}}}",
        "?T{+}{?S{?B{N0}{-}}{N0}}",
        "-",
    ]

    trees = validate_fsm(fsm_lines)
    print("FSM validated OK\n")

    # Test 1: Open 5x5
    print("=== Test 1: Open 5x5, (0,0)->(4,4) ===")
    grid = [[0] * 5 for _ in range(5)]
    result = run_fsm(trees, grid, 0, 0, 1, 4, 4, trace=True)
    print(f"Result: {result}\n")

    # Test 2: Wall with gap
    print("=== Test 2: Wall with gap ===")
    grid2 = make_grid([
        ".....",
        ".....",
        "####.",
        ".....",
        ".....",
    ])
    result = run_fsm(trees, grid2, 0, 0, 1, 4, 4, trace=True)
    print(f"Result: {result}\n")

    # Test 3: Unreachable
    print("=== Test 3: Unreachable ===")
    grid3 = make_grid([
        ".....",
        ".....",
        "#####",
        ".....",
        ".....",
    ])
    result = run_fsm(trees, grid3, 0, 0, 1, 4, 4, trace=True)
    print(f"Result: {result}\n")

    # Test 4: Simple maze
    print("=== Test 4: Simple maze ===")
    grid4 = make_grid([
        ".....",
        ".###.",
        ".#...",
        ".#.#.",
        "...#.",
    ])
    result = run_fsm(trees, grid4, 0, 0, 1, 4, 4, trace=True)
    print(f"Result: {result}\n")

    # Test 5: Bug starts at target
    print("=== Test 5: Already at target ===")
    grid5 = [[0] * 5 for _ in range(5)]
    result = run_fsm(trees, grid5, 2, 2, 0, 2, 2, trace=True)
    print(f"Result: {result}\n")
