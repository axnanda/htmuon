import random, sys
def gen(fn, n, seed, star_out, star_in, extra_m, narrow_frac, budget_mult):
    rng = random.Random(seed)
    Q = [rng.uniform(0, 100) for _ in range(n)]
    O = [rng.randint(0, 50000) for _ in range(n)]
    pin = [rng.randint(1, 10000) for _ in range(n)]
    pout = [rng.randint(1, 10000) for _ in range(n)]
    L0 = rng.randint(1, 200000)
    hidden = list(range(n)); rng.shuffle(hidden)
    pos = {a: i for i, a in enumerate(hidden)}
    E = set()
    # star out: hidden[0] precedes star_out agents placed later; star in: star_in agents precede one late agent
    for k in range(1, star_out + 1): E.add((hidden[0], hidden[k * 3]))
    tgt = hidden[n - 1]
    for k in range(star_in): E.add((hidden[n - 2 - k * 3], tgt))
    while len(E) < star_out + star_in + extra_m:
        a, b = sorted(rng.sample(range(n), 2)); E.add((hidden[a], hidden[b]))
    win = []
    for i in range(n):
        if rng.random() < narrow_frac:
            p = pos[i] + 1; w = max(1, n // 10)
            l = max(1, p - rng.randint(0, w)); r = min(n, p + rng.randint(0, w)); win.append((l, r))
        else: win.append((1, n))
    # cost of hidden order
    T = L0; C = 0
    for a in hidden: C += pin[a] * T + pout[a] * O[a]; T += O[a]
    B = int(C * budget_mult)
    with open(fn, 'w') as f:
        f.write(f"{n} {L0} {B}\n")
        for i in range(n): f.write(f"{Q[i]:.3f} {O[i]} {pin[i]} {pout[i]}\n")
        for i in range(n): f.write(' '.join('0' if i == j else f"{rng.uniform(0,100):.3f}" for j in range(n)) + "\n")
        for i in range(n): f.write(' '.join('0' if i == j else f"{rng.uniform(0,1):.3f}" for j in range(n)) + "\n")
        f.write(f"{len(E)}\n")
        for a, b in E: f.write(f"{a+1} {b+1}\n")
        for l, r in win: f.write(f"{l} {r}\n")
gen('ovf1.txt', 300, 1, 40, 40, 200, 0.2, 1.6)     # degrees 40 (overflow, anyOvf)
gen('ovf2.txt', 400, 2, 12, 14, 300, 0.3, 1.4)     # max degree 12-14 (16 slots, no overflow)
gen('ovf3.txt', 250, 3, 30, 0, 100, 0.5, 1.2)      # out-star 30, narrow windows
gen('ovf4.txt', 500, 4, 20, 20, 2000, 0.25, 1.05)  # dense + stars, tight-ish budget
