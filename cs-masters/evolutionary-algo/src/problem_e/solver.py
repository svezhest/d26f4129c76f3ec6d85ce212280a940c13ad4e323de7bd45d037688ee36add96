import sys


def solve(input_stream=None, output_stream=None):
    inp = input_stream or sys.stdin
    n = int(inp.readline())
    result = find_optimal_k(n)
    out = output_stream or sys.stdout
    for k in result:
        out.write(f"{k}\n")


def find_optimal_k(n):
    result = []
    for f in range(n):
        k = n // (f + 1)
        if k < 1:
            k = 1
        if k > n:
            k = n
        result.append(k)
    return result


if __name__ == "__main__":
    solve()
