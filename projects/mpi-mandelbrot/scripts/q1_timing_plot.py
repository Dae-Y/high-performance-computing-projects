import matplotlib.pyplot as plt

# Q1 timing data
ranks = list(range(10))
computation = [0.204641, 0.266716, 1.524665, 31.033137, 78.219370,
               78.148415, 31.120751, 1.540425, 0.267323, 0.205541]
waiting = [78.015136, 77.953068, 76.695116, 47.186644, 0.000413,
           0.071372, 47.099030, 76.679360, 77.952460, 78.014237]
communication = [0.208087, 0.036098, 0.079376, 0.035794, 0.166433,
                 0.036125, 0.080752, 0.036864, 0.208826, 0.036659]

fig, ax = plt.subplots(figsize=(11, 6))

# Horizontal stacked bars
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
ax.set_title("Task 1: Block Partitioning Timing Breakdown")
ax.set_yticks(ranks)
ax.invert_yaxis()  # rank 0 on top
ax.legend()
ax.grid(axis="x", linestyle="--", alpha=0.5)

plt.tight_layout()
plt.savefig("q1_timing_breakdown.png", dpi=300)
plt.show()
