# PHYS4004 Lecture Summary — Introduction to Quantum Computing

**Lecture:** 05.21 Quantum Computing  
**Topic:** Introduction to Quantum Computing, quantum circuits, quantum algorithms, and QAOA  
**Focus:** Concepts + key mathematical notation

---

## 1. Big picture

Quantum computing is computation where information is encoded in **quantum states**, usually **qubits**. Unlike classical bits, qubits can use quantum phenomena such as:

- **Superposition** — a quantum state can be a linear combination of basis states.
- **Interference** — complex phases can amplify or cancel amplitudes.
- **Entanglement** — the measurement result of one qubit can constrain the possible results of another.

Quantum computers are not simply “faster classical computers.” They are useful only for certain problem structures, and programming them often means thinking closer to hardware-level operations: quantum gates, circuits, pulses, and measurements.

Pawsey’s Quantum Supercomputing Innovation Hub focuses on connecting **quantum computing** with **classical HPC** so researchers can explore hybrid quantum-classical workflows.

---

## 2. Classical bits vs qubits

A classical bit is either `0` or `1`. A qubit uses two basis states, usually written as:

$$
|0\rangle =
\begin{bmatrix}
1 \\
0
\end{bmatrix},
\qquad
|1\rangle =
\begin{bmatrix}
0 \\
1
\end{bmatrix}.
$$

These are called the **computational basis** states.

A general single-qubit state is:

$$
|\psi\rangle = \alpha |0\rangle + \beta |1\rangle,
$$

where $\alpha$ and $\beta$ are complex numbers. They are called **probability amplitudes**. The normalisation condition is:

$$
|\alpha|^2 + |\beta|^2 = 1.
$$

The key difference is that the qubit state stores information in both the **magnitude** and **phase** of its amplitudes.

---

## 3. Tensor products and multi-qubit states

Multiple qubits are combined using the **tensor product** $\otimes$.

For example:

$$
|0\rangle \otimes |0\rangle = |00\rangle
= \begin{bmatrix}
1 \\
0 \\
0 \\
0
\end{bmatrix},
$$

$$
|0\rangle \otimes |1\rangle = |01\rangle
= \begin{bmatrix}
0 \\
1 \\
0 \\
0
\end{bmatrix}.
$$

For two qubits, the computational basis is:

$$
|00\rangle,\ |01\rangle,\ |10\rangle,\ |11\rangle.
$$

These can also be labelled by base-10 integers:

$$
|00\rangle = |0\rangle,\quad
|01\rangle = |1\rangle,\quad
|10\rangle = |2\rangle,\quad
|11\rangle = |3\rangle.
$$

For $n$ qubits, the number of computational basis states is:

$$
2^n.
$$

That doubling is the source of both the power and the difficulty of simulating quantum systems classically.

---

## 4. Superposition in a two-qubit system

If each qubit is in a superposition, then the two-qubit system is:

$$
|\psi\rangle
= (\alpha_0 |0\rangle + \beta_0 |1\rangle)
\otimes
(\alpha_1 |0\rangle + \beta_1 |1\rangle).
$$

Expanding this gives:

$$
|\psi\rangle
= \alpha_0\alpha_1 |00\rangle
+ \alpha_0\beta_1 |01\rangle
+ \beta_0\alpha_1 |10\rangle
+ \beta_0\beta_1 |11\rangle.
$$

So, a two-qubit state has four amplitudes. An $n$-qubit state has $2^n$ amplitudes.

---

## 5. Interference

The amplitudes $\alpha$ and $\beta$ are complex numbers, so they contain phase information. These phases allow **constructive** and **destructive** interference.

A useful way to think about quantum algorithms is:

- wrong or low-quality solutions should interfere destructively,
- correct or high-quality solutions should interfere constructively,
- measurement should then be more likely to return useful states.

Superposition alone is not enough. A quantum algorithm must arrange the amplitudes so useful information can actually be extracted.

---

## 6. Measurement and probability

Measurement collapses a quantum state into one computational basis state.

If the system is in state $|\psi\rangle$, the probability of measuring basis state $|k\rangle$ is:

$$
P(k) = |\langle k | \psi \rangle|^2.
$$

For example, if:

$$
|\psi\rangle
= \alpha_0\alpha_1 |00\rangle
+ \alpha_0\beta_1 |01\rangle
+ \beta_0\alpha_1 |10\rangle
+ \beta_0\beta_1 |11\rangle,
$$

then:

$$
P(|01\rangle) = |\alpha_0\beta_1|^2.
$$

Because the full state vector describes a valid quantum state, all measurement probabilities must sum to one:

$$
\sum_k |\langle k | \psi \rangle|^2 = 1.
$$

Computational basis states are orthonormal:

$$
\langle k | k' \rangle = \delta_{k,k'}
= \begin{cases}
1, & k = k', \\
0, & k \ne k'.
\end{cases}
$$

---

## 7. Entanglement

Entanglement occurs when the state of a multi-qubit system cannot be separated into independent states for each qubit.

A key example is the Bell state:

$$
|\psi\rangle
= \frac{1}{\sqrt{2}}(|00\rangle + |11\rangle).
$$

If this state is measured, the possible outcomes are:

- $|00\rangle$ with probability $1/2$,
- $|11\rangle$ with probability $1/2$.

The outcomes $|01\rangle$ and $|10\rangle$ have probability zero. This means measuring one qubit determines what the other qubit must be.

Computationally, entanglement allows **controlled operations**, which are somewhat analogous to classical `if then` logic.

---

## 8. Unitary operators and quantum circuits

Quantum states are transformed by **unitary operators**.

A quantum operation maps:

$$
|\psi'\rangle = U |\psi\rangle.
$$

For an $n$-qubit system, $U$ is a matrix of size:

$$
2^n \times 2^n.
$$

A unitary operator preserves total probability:

$$
U^\dagger U = I.
$$

Its inverse is its conjugate transpose:

$$
U^{-1} = U^\dagger.
$$

Therefore, quantum computation is **reversible** at the unitary-operation level.

A **quantum circuit** is a diagrammatic representation of a quantum program. It shows:

- qubit registers,
- gates/unitaries applied to those qubits,
- controlled operations,
- final measurement.

---

## 9. Analogue vs digital quantum computing

### Analogue quantum computing

Analogue quantum computing continuously manipulates quantum states through engineered physical interactions.

A simplified description is:

$$
U(t)|\psi\rangle = |\psi'\rangle.
$$

It is less general-purpose, but useful for some optimisation, graph-based, and physical-simulation problems.

### Digital quantum computing

Digital quantum computing uses discrete gates, analogous to logic gates in classical computing.

A sequence of gates acts as:

$$
U_2 U_1 U_0 |\psi\rangle = |\psi'\rangle.
$$

Digital systems are more versatile and are the basis for universal quantum computers, but they are currently strongly limited by noise and error correction challenges.

---

## 10. Current quantum computing landscape: NISQ era

We are currently in the **Noisy Intermediate-Scale Quantum (NISQ)** era.

Important limitations:

- devices are noisy,
- gate fidelities are imperfect,
- qubit counts are still limited,
- circuit execution is much slower than classical CPU clock speeds,
- different hardware platforms vary significantly.

Classical computers are mature, production-scale machines. Quantum computers are still experimental and problem-specific.

Hardware approaches include:

- **Analogue:** superconducting flux qubits, neutral atoms.
- **Digital:** superconducting qubits, trapped ions, neutral atoms, silicon spin qubits, diamond-based qubits, photonic qubits, silicon photonic qubits.

---

## 11. Quantum parallelism

Consider a bijective function on $n$-bit strings:

$$
f : \{0,1\}^n \rightarrow \{0,1\}^n.
$$

The domain has:

$$
N = 2^n
$$

possible inputs.

A quantum computer can represent the function using a unitary $U_f$ such that:

$$
U_f |x\rangle = |f(x)\rangle.
$$

If we prepare a uniform superposition over all inputs:

$$
|s\rangle
= \frac{1}{\sqrt{N}} \sum_{x=0}^{N-1} |x\rangle,
$$

then applying $U_f$ gives:

$$
U_f |s\rangle
= \frac{1}{\sqrt{N}} \sum_{x=0}^{N-1} |f(x)\rangle.
$$

This is the idea of **quantum parallelism**: the unitary acts on the whole superposition.

However, this alone does **not** give an algorithmic advantage. To get a real speedup, two things are needed:

1. $U_f$ must be implemented using a non-exponential number of qubits and gates.
2. The output state must be manipulated so useful information can be obtained using a small number of measurements.

---

## 12. Adiabatic quantum computing

Adiabatic quantum computing is often used for combinatorial optimisation.

The idea is:

1. Define an initial Hamiltonian $H_0$ that is easy to prepare.
2. Define a final Hamiltonian $H_1$ whose ground state encodes the solution.
3. Slowly evolve the system from $H_0$ to $H_1$.

A common encoding is:

$$
H_1 = \sum_{x=0}^{N-1} f(x)|x\rangle\langle x|.
$$

The time-dependent Hamiltonian is:

$$
H(t) = (1 - s(t))H_0 + s(t)H_1,
$$

where:

$$
s(t): 0 \rightarrow 1.
$$

If the evolution is sufficiently slow, the system remains near the ground state. Measuring at the end should reveal the solution.

Quantum annealers, such as D-Wave systems, are specialised devices for this type of computation.

---

## 13. Variational quantum circuits

A **variational quantum circuit** is a quantum circuit with adjustable parameters, often rotation angles.

A typical hybrid quantum-classical loop is:

1. Prepare a quantum state using a parameterised circuit.
2. Measure the circuit output.
3. Use the measurements to compute an objective function.
4. A classical optimiser updates the parameters.
5. Repeat until convergence.

A compact way to write this is:

$$
|\psi(\boldsymbol{\theta})\rangle
= U(\boldsymbol{\theta}) |0\cdots0\rangle.
$$

Then the classical optimiser tries to minimise or maximise an expectation value:

$$
F(\boldsymbol{\theta})
= \langle \psi(\boldsymbol{\theta}) | C | \psi(\boldsymbol{\theta}) \rangle.
$$

This model is important for near-term quantum computing because it can work with relatively shallow circuits and a classical feedback loop.

---

## 14. The Max-Cut problem

Given a graph, the **Max-Cut** problem asks us to divide vertices into two sets so that the number of edges crossing between the two sets is maximised.

For binary variables $z_i \in \{0,1\}$, the cut value can be written as:

$$
C(\mathbf{z})
= \sum_{(i,j)\in E} \mathbf{1}[z_i \ne z_j].
$$

Using spin variables $s_i \in \{-1,+1\}$, an equivalent form is:

$$
C(\mathbf{s})
= \sum_{(i,j)\in E} \frac{1 - s_i s_j}{2}.
$$

Max-Cut is useful as a teaching example because:

- it is easy to state,
- it is computationally hard in general,
- many optimisation problems can be mapped into similar forms,
- it can be expressed naturally on a quantum computer.

---

## 15. QAOA: Quantum Approximate Optimisation Algorithm

QAOA aims to find optimal or near-optimal solutions to combinatorial optimisation problems such as Max-Cut.

The main idea:

- represent each candidate solution as a computational basis state $|\mathbf{z}\rangle$,
- use a variational circuit to amplify high-quality solutions,
- use a classical optimiser to tune the circuit parameters.

### Step 1: Prepare a uniform superposition

Apply a Hadamard gate to each qubit:

$$
H|0\rangle
= \frac{1}{\sqrt{2}}(|0\rangle + |1\rangle).
$$

For $n$ qubits:

$$
|s\rangle
= H^{\otimes n}|0\rangle^{\otimes n}
= \frac{1}{\sqrt{2^n}} \sum_{\mathbf{z}} |\mathbf{z}\rangle.
$$

This creates equal amplitude over all possible bit-string solutions.

### Step 2: Apply a cost/phase unitary

The cost unitary changes the phase of each basis state according to its cost:

$$
U_C(\gamma)|\mathbf{z}\rangle
= e^{-i\gamma C(\mathbf{z})}|\mathbf{z}\rangle.
$$

Here:

- $C(\mathbf{z})$ is the cost or cut value of solution $\mathbf{z}$,
- $\gamma$ is a variational parameter.

The lecture describes this as rotating the phase by an amount proportional to:

$$
\gamma C(\mathbf{z}).
$$

### Step 3: Apply a mixing unitary

The mixing unitary transfers amplitude between basis states. It is often implemented using $X$-rotations:

$$
U_B(\beta)
= \prod_{j=1}^{n} e^{-i\beta X_j}.
$$

Here $\beta$ is another variational parameter.

The cost phase and mixing unitary together create interference. Ideally, poor solutions lose amplitude and good solutions gain amplitude.

### Step 4: Repeat for $p$ layers

For $p$ QAOA layers, the parameter sets are:

$$
\boldsymbol{\gamma}
= (\gamma_1, \gamma_2, \ldots, \gamma_p),
\qquad
\boldsymbol{\beta}
= (\beta_1, \beta_2, \ldots, \beta_p).
$$

The full QAOA state can be written as:

$$
|\psi(\boldsymbol{\gamma},\boldsymbol{\beta})\rangle
=
U_B(\beta_p)U_C(\gamma_p)
\cdots
U_B(\beta_1)U_C(\gamma_1)|s\rangle.
$$

The classical optimiser updates $\boldsymbol{\gamma}$ and $\boldsymbol{\beta}$ to maximise the expected solution quality:

$$
F(\boldsymbol{\gamma},\boldsymbol{\beta})
=
\langle \psi(\boldsymbol{\gamma},\boldsymbol{\beta}) |
C
| \psi(\boldsymbol{\gamma},\boldsymbol{\beta}) \rangle.
$$

As $F$ increases, the probability of measuring an optimal or near-optimal solution should increase.

---

## 16. Key takeaways

- A qubit state is a complex vector, not simply a hidden classical `0` or `1`.
- $n$ qubits require $2^n$ amplitudes to describe classically.
- Measurement probabilities come from squared amplitudes.
- Interference is the mechanism that lets quantum algorithms amplify useful answers.
- Entanglement enables correlations and controlled operations that are not classical.
- Quantum circuits apply unitary gates and end with measurement.
- Current devices are NISQ devices: useful to study, but noisy and limited.
- Quantum parallelism is powerful, but only useful when paired with efficient state manipulation and measurement strategy.
- Variational circuits and QAOA are important near-term hybrid quantum-classical algorithms.
- Max-Cut is a standard example because it is simple to state, hard to solve exactly at scale, and easy to map to quantum optimisation.

