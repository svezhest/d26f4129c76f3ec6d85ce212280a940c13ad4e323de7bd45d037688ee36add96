import sys


def solve(input_stream=None, output_stream=None):
    inp = input_stream or sys.stdin
    out = output_stream or sys.stdout

    first_line = inp.readline().split()
    if not first_line:
        return
    n = int(first_line[0])
    fit = int(first_line[1])

    budget = (3 * n + 3) // 4 + 100
    qused = 0
    initial_fit = fit
    need = [None] * (n + 1)
    toggled = [0] * (n + 1)

    def flip(indices):
        nonlocal fit, qused
        if qused >= budget:
            raise RuntimeError("budget exhausted")
        out.write(" ".join(str(i) for i in indices) + "\n")
        out.flush()
        qused += 1
        line = inp.readline()
        if not line or not line.strip():
            raise EOFError()
        fit = int(line)
        return fit

    try:
        fit_after = flip([1])
        toggled[1] += 1
        if fit_after == n:
            return
        need[1] = (fit_after > initial_fit)

        i = 2
        while i < n and qused < budget:
            old = fit
            new = flip([1, i])
            toggled[1] += 1
            toggled[i] += 1
            delta = new - old
            bit1_was_correct = (need[1] == ((i - 1) & 1))
            need[i] = (delta == 0) if bit1_was_correct else (delta == 2)
            if fit == n:
                return
            i += 1

        total_wrong = n - initial_fit
        known_sum = sum(1 for i in range(1, n) if need[i] is not None and need[i])
        unknown = [i for i in range(1, n) if need[i] is None]
        remaining = total_wrong - known_sum
        for idx in unknown:
            need[idx] = (remaining > 0)
            if remaining > 0:
                remaining -= 1
        need[n] = (remaining > 0)

        to_fix = [i for i in range(1, n + 1)
                  if need[i] is not None and need[i] != (toggled[i] & 1)]
        if to_fix and qused < budget:
            flip(to_fix)

    except (BrokenPipeError, IOError, EOFError):
        pass


if __name__ == "__main__":
    solve()
