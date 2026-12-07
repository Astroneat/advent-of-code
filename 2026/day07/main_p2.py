import re
import sympy as sp

def solve(defs):
    eqs = []
    names = set()

    for line in defs.splitlines():
        line = line.strip()

        if (m := re.fullmatch(fr"(\w+) is at (\d+),(\d+)", line)) is not None:
            a, x, y = m.groups()
            eqs.append(("equal", a, int(x), int(y)))
            names.add(a)
        
        elif (m := re.fullmatch(fr"(\w+) is ([-+]?\d+),([-+]?\d+) from (\w+)", line)) is not None:
            a, x, y, b = m.groups()
            eqs.append(("offset", a, int(x), int(y), b))
            names.update([a, b])
        
        elif (m := re.fullmatch(fr"(\w+) is between (\w+) and (\w+)", line)) is not None:
            mid, a, b = m.groups()
            eqs.append(("middle", mid, a, b))
            names.update([mid, a, b])

    idx = {name: i for i, name in enumerate(names)}

    A = sp.zeros(len(eqs), len(names))
    results = []

    for i, eq in enumerate(eqs):
        op = eq[0]
        if op == "equal":
            _, a, _, _ = eq
            A[i, idx[a]] = 1
        elif op == "offset":
            _, a, _, _, b = eq
            A[i, idx[a]] += 1
            A[i, idx[b]] -= 1
        else:
            _, mid, a, b = eq
            A[i, idx[a]] -= 1
            A[i, idx[b]] -= 1
            A[i, idx[mid]] += 2

    for axis in range(2):
        B = sp.zeros(len(eqs), 1)
        for i, eq in enumerate(eqs):
            # print(i, eq)
            op = eq[0]
            if op == "equal":
                _, _, x, y = eq
                B[i] = x if axis == 0 else y
            elif op == "offset":
                _, _, dx, dy, _ = eq
                B[i] = dx if axis == 0 else dy

        sol, params = A.gauss_jordan_solve(B)
        X = sp.simplify(sol[idx["X"]])
        if X.free_symbols:
            raise ValueError("X is not unique")
        
        results.append(X)
    return results

def main():
    with open("input.txt", "r") as input:
        content = input.read()
        results = solve(content)
        print(results)


if __name__ == '__main__':
    main()