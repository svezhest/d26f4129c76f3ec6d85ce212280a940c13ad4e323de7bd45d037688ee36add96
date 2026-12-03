import random
import sys
import time


def _route_cost(dist, n, route):
    cost = 0
    for i in range(n - 1):
        cost += dist[route[i]][route[i + 1]]
    cost += dist[route[-1]][route[0]]
    return cost


def _nearest_neighbor(dist, n, start):
    visited = [False] * n
    route = [0] * n
    route[0] = start
    visited[start] = True
    for k in range(1, n):
        last = route[k - 1]
        best_d = 9e9
        best_j = -1
        row = dist[last]
        for j in range(n):
            if not visited[j] and row[j] < best_d:
                best_d = row[j]
                best_j = j
        route[k] = best_j
        visited[best_j] = True
    return route


def _build_nn(dist, n, k):
    nn = []
    for i in range(n):
        row = dist[i]
        pairs = [(row[j], j) for j in range(n) if j != i]
        pairs.sort()
        nn.append([j for _, j in pairs[:k]])
    return nn


def _two_opt_nn(dist, nn, n, route):
    n_1 = n - 1
    pos = [0] * n
    for idx, v in enumerate(route):
        pos[v] = idx
    improved = True
    while improved:
        improved = False
        for i in range(n_1):
            a = route[i]
            b = route[i + 1]
            dab = dist[a][b]
            for nb in nn[a]:
                j = pos[nb]
                if j <= i + 1:
                    continue
                if i == 0 and j == n - 1:
                    continue
                c = route[j]
                d = route[(j + 1) % n]
                if dist[a][c] + dist[b][d] < dab + dist[c][d]:
                    left, right = i + 1, j
                    while left < right:
                        route[left], route[right] = route[right], route[left]
                        pos[route[left]] = left
                        pos[route[right]] = right
                        left += 1
                        right -= 1
                    improved = True
                    break
    return route


def _two_opt_raw(dist, n, route):
    n_1 = n - 1
    improved = True
    while improved:
        improved = False
        for i in range(n_1):
            a = route[i]
            b = route[i + 1]
            dab = dist[a][b]
            j_max = n if i > 0 else n - 1
            for j in range(i + 2, j_max):
                c = route[j]
                d = route[(j + 1) % n]
                gain = dab + dist[c][d] - dist[a][c] - dist[b][d]
                if gain > 1e-9:
                    left, right = i + 1, j
                    while left < right:
                        route[left], route[right] = route[right], route[left]
                        left += 1
                        right -= 1
                    improved = True
                    break
            if improved:
                break
    return route


def _double_bridge(n, route, rng, depth=2):
    for _ in range(depth):
        if n < 8:
            continue
        p1, p2, p3 = sorted(rng.sample(range(1, n), 3))
        route = route[:p1] + route[p2:p3] + route[p1:p2] + route[p3:]
    return route


def _or_opt(dist, n, route):
    """Relocate segments of length 1, 2, 3 to a better position. Standard LK-light
    move that complements 2-opt — escapes 2-opt local minima cheaply (O(n^2) per pass).
    """
    improved_any = False
    changed = True
    while changed:
        changed = False
        for seg_len in (1, 2, 3):
            if seg_len >= n - 1:
                continue
            i = 1
            while i + seg_len <= n:
                a = route[i - 1]
                s0 = route[i]
                s1 = route[i + seg_len - 1]
                f = route[(i + seg_len) % n]
                d_remove = dist[a][s0] + dist[s1][f] - dist[a][f]
                if d_remove <= 0:
                    i += 1
                    continue
                best_gain = 0
                best_j = -1
                best_rev = False
                for j in range(n):
                    if i - 1 <= j <= i + seg_len - 1:
                        continue
                    if j == n - 1 and i == 0:
                        continue
                    c = route[j]
                    e = route[(j + 1) % n]
                    d_ce = dist[c][e]
                    d_add_f = dist[c][s0] + dist[s1][e] - d_ce
                    gain_f = d_remove - d_add_f
                    if gain_f > best_gain:
                        best_gain = gain_f
                        best_j = j
                        best_rev = False
                    if seg_len > 1:
                        d_add_r = dist[c][s1] + dist[s0][e] - d_ce
                        gain_r = d_remove - d_add_r
                        if gain_r > best_gain:
                            best_gain = gain_r
                            best_j = j
                            best_rev = True
                if best_j >= 0:
                    seg = route[i:i + seg_len]
                    if best_rev:
                        seg.reverse()
                    rest = route[:i] + route[i + seg_len:]
                    target_val = route[best_j]
                    insert_pos = rest.index(target_val)
                    route = rest[:insert_pos + 1] + seg + rest[insert_pos + 1:]
                    improved_any = True
                    changed = True
                    break
                i += 1
            if changed:
                break
    return route, improved_any


def _best_3opt_move(dist, nn, n, route):
    pos = [0] * n
    for idx, v in enumerate(route):
        pos[v] = idx
    best_gain = 0
    best_move = None

    for i in range(n):
        a = route[i]
        b = route[(i + 1) % n]
        d_ii1 = dist[a][b]

        # Collect candidate k positions from both nn[a] and nn[b]
        seen_k = set()
        k_cands = []
        for nb in nn[a]:
            k = pos[nb]
            if k not in seen_k:
                seen_k.add(k)
                k_cands.append(k)
        for nb in nn[b]:
            k = pos[nb]
            if k not in seen_k:
                seen_k.add(k)
                k_cands.append(k)

        for nb_j in nn[a]:
            j = pos[nb_j]
            if j <= i + 1:
                continue
            if i == 0 and j == n - 1:
                continue
            c = route[j]
            d = route[(j + 1) % n]
            d_jj1 = dist[c][d]

            for nb_k in k_cands:
                k = nb_k
                if k <= j + 1:
                    continue
                e = route[k]
                f = route[(k + 1) % n]
                d_kk1 = dist[e][f]

                d_ij1 = dist[a][d]
                d_ki1 = dist[e][b]
                d_jk1 = dist[c][f]
                gain = d_ij1 + d_ki1 + d_jk1 - d_ii1 - d_jj1 - d_kk1
                if gain < best_gain:
                    best_gain = gain
                    best_move = (4, i, j, k, gain)

                d_ij = dist[a][c]
                d_i1k = dist[b][e]
                d_j1k1 = dist[d][f]
                gain = d_ij + d_i1k + d_j1k1 - d_ii1 - d_jj1 - d_kk1
                if gain < best_gain:
                    best_gain = gain
                    best_move = (3, i, j, k, gain)

                d_kj = dist[e][c]
                d_i1k1 = dist[b][f]
                gain = d_ij1 + d_kj + d_i1k1 - d_ii1 - d_jj1 - d_kk1
                if gain < best_gain:
                    best_gain = gain
                    best_move = (5, i, j, k, gain)

                d_ik = dist[a][e]
                d_j1i1 = dist[d][b]
                gain = d_ik + d_j1i1 + d_jk1 - d_ii1 - d_jj1 - d_kk1
                if gain < best_gain:
                    best_gain = gain
                    best_move = (6, i, j, k, gain)

    return best_move


def _apply_3opt(route, tp, i, j, k):
    if tp == 4:
        return route[:i + 1] + route[j + 1:k + 1] + route[i + 1:j + 1] + route[k + 1:]
    if tp == 3:
        return route[:i + 1] + route[i + 1:j + 1][::-1] + route[j + 1:k + 1][::-1] + route[k + 1:]
    if tp == 5:
        return route[:i + 1] + route[j + 1:k + 1] + route[i + 1:j + 1][::-1] + route[k + 1:]
    if tp == 6:
        return route[:i + 1] + route[j + 1:k + 1][::-1] + route[i + 1:j + 1] + route[k + 1:]
    return route[:]


def solve(input_stream=None, output_stream=None):
    inp = input_stream or sys.stdin
    out = output_stream or sys.stdout
    data = inp.read().split()
    it = iter(data)
    n = int(next(it))
    expected = n * (n - 1) // 2
    if len(data) == expected + 2:
        abest = int(next(it))
    else:
        abest = None

    dist = [[0] * n for _ in range(n)]
    for i in range(1, n):
        row_i = dist[i]
        for j in range(i):
            d = int(next(it))
            row_i[j] = d
            dist[j][i] = d

    start_time = time.time()
    limit = 9.0
    best_route = None
    best_cost = float('inf')
    rng = random.Random(42)

    use_nn = n > 100
    k_nn = min(80, max(20, n // 5))
    nn_lists = _build_nn(dist, n, k_nn) if use_nn else None
    two_opt_fn = (lambda r: _two_opt_nn(dist, nn_lists, n, r)) if use_nn else (lambda r: _two_opt_raw(dist, n, r))

    def cost_of(t):
        return _route_cost(dist, n, t)

    # Phase 1: Multi-start NN + 2-opt
    ms_end = start_time + 3.0
    starts_tried = set()
    while time.time() < ms_end:
        s = rng.randint(0, n - 1)
        if len(starts_tried) >= n:
            break
        while s in starts_tried:
            s = rng.randint(0, n - 1)
        starts_tried.add(s)
        t = _nearest_neighbor(dist, n, s)
        t = two_opt_fn(t)
        tc = cost_of(t)
        if tc < best_cost:
            best_cost = tc
            best_route = t[:]

    # Phase 1.5: Or-opt + 2-opt on current best (escapes 2-opt local minima).
    if best_route is not None and n >= 4 and time.time() - start_time < limit * 0.55:
        t = best_route[:]
        for _ in range(6):
            t, imp = _or_opt(dist, n, t)
            if not imp:
                break
            t = two_opt_fn(t)
            tc = cost_of(t)
            if tc < best_cost:
                best_cost = tc
                best_route = t[:]
            if time.time() - start_time > limit * 0.55:
                break

    # Phase 2: 3-opt post-processing on best tour
    if use_nn and n > 50:
        t = best_route[:]
        for _ in range(30):
            if time.time() - start_time >= limit * 0.7:
                break
            move = _best_3opt_move(dist, nn_lists, n, t)
            if move is None:
                break
            tp, i, j, k, gain = move
            if gain >= 0:
                break
            t = _apply_3opt(t, tp, i, j, k)
            t = two_opt_fn(t)
            tc = cost_of(t)
            if tc < best_cost:
                best_cost = tc
                best_route = t[:]

    # Phase 3: ILS refinement
    if best_route:
        route = best_route[:]
        route_cost = best_cost
        stuck = 0
        while time.time() - start_time < limit * 0.97 and stuck < 100000:
            if time.time() - start_time > limit * 0.95:
                break
            best_new = None
            best_new_c = 9e9

            for _ in range(4):
                p = route[:]
                p = _double_bridge(n, p, rng, rng.randint(1, 3))
                t = two_opt_fn(p)
                tc = cost_of(t)
                if tc < best_new_c:
                    best_new_c = tc
                    best_new = t[:]

            p = route[:]
            seg_len = max(2, min(60, n // 5))
            if seg_len < n:
                si = rng.randint(0, n - seg_len - 1)
                sj = si + seg_len - 1
                sk = rng.randint(0, n - 1)
                while si <= sk <= sj:
                    sk = rng.randint(0, n - 1)
                seg = p[si:sj + 1]
                rem = p[:si] + p[sj + 1:]
                if sk < si:
                    pos = sk
                else:
                    pos = sk - seg_len
                p = rem[:pos] + seg + rem[pos:]
                t = two_opt_fn(p)
                tc = cost_of(t)
                if tc < best_new_c:
                    best_new_c = tc
                    best_new = t[:]

            if best_new_c < best_cost:
                best_cost = best_new_c
                best_route = best_new[:]
                stuck = 0
            if best_new_c < route_cost * 1.02:
                route = best_new[:]
                route_cost = best_new_c
            else:
                route = best_route[:]
                route_cost = best_cost
                stuck += 1

    out.write(" ".join(str(v + 1) for v in best_route) + "\n")


if __name__ == "__main__":
    solve()
