import matplotlib.pyplot as plt

# Q2 timing data
ranks = list(range(11))

computation = [
    0.000000,
    22.280719, 22.282419, 22.284775, 22.281014, 22.280717,
    22.281539, 22.282060, 22.280552, 22.283152, 22.278473
]

waiting = [
    22.157878,
    0.011923, 0.013874, 0.011698, 0.013890, 0.011361,
    0.012869, 0.011080, 0.014249, 0.011445, 0.013722
]

communication = [
    0.145723,
    0.008469, 0.005197, 0.007138, 0.006971, 0.008681,
    0.007865, 0.008170, 0.006911, 0.008362, 0.010456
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
ax.set_title("Task 2: Master-Worker Timing Breakdown")
ax.set_yticks(ranks)
ax.invert_yaxis()   # rank 0 on top
ax.legend()
ax.grid(axis="x", linestyle="--", alpha=0.5)

plt.tight_layout()
plt.savefig("q2_timing_breakdown.png", dpi=300)
plt.show()