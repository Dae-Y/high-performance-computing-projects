import matplotlib.pyplot as plt

# Q3 timing data
ranks = list(range(10))

computation = [
    22.289192, 22.263426, 22.301541, 22.280748, 22.300482,
    22.279675, 22.299885, 22.274835, 22.290742, 22.266824
]

waiting = [
    0.012701, 0.038469, 0.000355, 0.021153, 0.001424,
    0.022231, 0.002026, 0.027070, 0.011170, 0.035077
]

communication = [
    0.397371, 0.037214, 0.080846, 0.037517, 0.166623,
    0.036812, 0.080609, 0.037407, 0.209099, 0.037182
]

fig, ax = plt.subplots(figsize=(11, 6))

ax.barh(ranks, computation, label="Computation")
ax.barh(ranks, waiting, left=computation, label="Waiting")
ax.barh(
    ranks,
    communication,
    left=[c + w for c, w in zip(computation, waiting)],
    label="Communication"
)

ax.set_xlabel("Time (seconds)")
ax.set_ylabel("Rank")
ax.set_title("Task 3: Cyclic Partitioning Timing Breakdown")
ax.set_yticks(ranks)
ax.invert_yaxis()   # rank 0 on top
ax.legend()
ax.grid(axis="x", linestyle="--", alpha=0.5)

plt.tight_layout()
plt.savefig("q3_timing_breakdown.png", dpi=300)
plt.show()
