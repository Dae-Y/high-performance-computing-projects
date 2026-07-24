## 1. Big picture: why large-scale I/O matters

This is about a very common HPC problem:

> Your computation may be fast, but your data movement can become the bottleneck.

In small programs, we often think mainly about CPU/GPU speed. In large-scale scientific computing, we also need to think carefully about:

- where the data is stored,
- how large the data is,
- how fast it can be read/written,
- whether the data fits in memory,
- how to move code and results efficiently,
- and how to avoid creating unnecessary I/O pressure for other users.

The key message is:

> In HPC, good performance is not just about faster code. It is also about matching your workflow to the storage system.

---

## 2. The 4 Vs of big data

The big data problem using the **4 Vs**.

### 2.1 Volume

**Volume** means the amount of data is large.

Problems:

- Storage costs money.
- Not all data fits in RAM.
- Not all data fits on one disk.
- Large data may need distributed storage or archival storage.

Example implication:

If your input data is hundreds of GB or TB, copying it to your laptop before processing is usually a bad idea.

### 2.2 Velocity

**Velocity** means the rate at which data is generated, transferred, read, or written.

Important idea:

- Cheap storage is often slow.
- Fast storage is expensive and limited.
- Data generation speed and storage speed may not match.
- I/O can be limited by network transport or latency.

**I/O is often the bottleneck for big data**.

### 2.3 Variety

**Variety** means data comes in different formats and structures.

Problems:

- Some file formats are easier to process efficiently than others.
- Some formats are good for storage but bad for random access.
- Your algorithm may not match the way the data is stored.

### 2.4 Veracity

**Veracity** is about data quality.

Main point:

> More data does not automatically mean better results.

Large data can still be noisy, biased, incomplete, duplicated, or poorly structured.

---

## 3. Processing and storage questions

Before starting a large computation, ask:

1. **Which data do I actually need?**
2. **Where is the data stored?**
3. **How long will it take to access or retrieve the data?**
4. **Where should I store the final output?**

This is especially important on HPC systems because storage tiers have different speed, size, and lifetime.

---

## 4. Bringing compute to the data

A major concept:

> Move the computation closer to the data, not the data closer to your laptop.

### Bad workflow

```text
Copy huge data from server/HPC/archive -> local machine -> process locally
```

Why this is bad:

- slow transfer,
- duplicated storage,
- local machine may not have enough RAM/disk,
- wastes network bandwidth.

### Better workflow

```text
Upload code/workflow to HPC or data location -> process near the data -> download only results
```

Why this is better:

- code is usually small,
- data stays near high-performance storage,
- only final output is transferred,
- less network and storage pressure.

---

## 5. Example: MWA data workflow

**Murchison Widefield Array (MWA)** as an example.

### Data source

```text
MWA -> ASVO
```

ASVO means the All-Sky Virtual Observatory.

### Data size

```text
50 GB per 5-minute observation
```

This is already large enough that careless copying becomes expensive.

### Data movement

```text
ASVO -> Pawsey
Pawsey -> desktop using scp or rsync
```

### Code movement

Code can be moved to HPC using:

- `cp`
- `git push` / `git pull`
- Docker or Singularity image push/pull

Practical takeaway:

> For large science data, keep the data on HPC/storage systems and move the code/workflow there.

---

## 6. Storage media: speed, cost, and capacity trade-off

To compare storage options:

| Storage type | Main advantage | Main weakness |
|---|---|---|
| SSD / NVMe | Fast | Expensive, smaller capacity |
| HDD | Larger and cheaper than SSD | Slower |
| Tape | Very cheap and huge capacity | Very slow access, archive-style |
| RAM disk | Extremely fast | Very small and temporary |

There is no perfect storage layer that is simultaneously:

- very fast,
- very cheap,
- very large,
- and permanent.

Also compares old and newer HDDs:

| Disk | Capacity | Transfer speed |
|---|---:|---:|
| Seagate Cheetah X15, 2001 | 18.4 GB | 160 MB/s |
| Seagate IronWolf Pro, 2019 | 10 TB | 600 MB/s |

Capacity increased much more than throughput. This means modern workflows can easily become I/O-limited.

### Amdahl's Law connection

Amdahl's Law says system speed-up is limited by the slowest component.

In this context:

> Even if the CPU/GPU is fast, slow disk or network I/O can limit the whole workflow.

---

## 7. Using multiple disks: RAID concepts

Multiple disks can be combined to improve throughput, capacity, or fault tolerance.

### RAID 0 - striping

Data is split across disks.

```text
Disk 1: Block 1, Block 3, Block 5, ...
Disk 2: Block 2, Block 4, Block 6, ...
```

Advantage:

- fast read/write,
- full disk capacity is usable.

Disadvantage:

- no fault tolerance.
- if one disk fails, the data can be lost.

### RAID 1 - mirroring

Data is duplicated across disks.

```text
Disk 1: Block 1, Block 2, Block 3
Disk 2: Block 1, Block 2, Block 3
```

Advantage:

- better fault tolerance.

Disadvantage:

- around 50% storage overhead.

### RAID 5 - parity

Data and parity information are distributed across disks.

Advantage:

- can tolerate one disk failure.
- less overhead than full mirroring.

Disadvantage:

- slower read/write than RAID 0 or RAID 10.
- parity calculation adds overhead.

### RAID 10 - stripe + mirror

RAID 10 combines RAID 0 and RAID 1.

Advantage:

- fast reads,
- good fault tolerance.

Disadvantage:

- high hardware cost,
- 50% storage overhead.

### RAID comparison summary

| RAID level | Min disks | Fault tolerance | Space overhead | Read speed | Write speed | Cost |
|---|---:|---|---|---|---|---|
| RAID 0 | 2 | None | None | Fast | Fast | Cheap |
| RAID 1 | 2 | 1 disk | 50% | Fast | Fair | High due to disks |
| RAID 5 | 3 | 1 disk | 1 disk | Slow | Slow | High |
| RAID 10 | 4 | 1 disk | 50% | Fast | Fair | High due to disks |

---

## 8. Lustre file system

Lustre is a high-performance parallel file system commonly used in HPC.

Main idea:

> Instead of one file server becoming a bottleneck, Lustre distributes data and metadata across many servers and storage targets.

Lustre is popular because it supports:

- scalable I/O,
- parallel reads/writes,
- large data-intensive applications,
- HPC workloads on major supercomputers.

### Traditional network file system vs Lustre

Traditional network file system:

```text
Many clients -> one server bottleneck -> storage
```

Lustre-style system:

```text
Many clients -> metadata servers + object storage servers -> many disks
```

This allows more clients to access data in parallel.

### Lustre components, simplified

| Component | Meaning |
|---|---|
| Client | Compute node or user process accessing files |
| Metadata server/target | Handles file names, directories, metadata |
| Object storage server/target | Stores actual file data blocks |
| Management target | Helps coordinate the file system |

---

## 9. Parallel I/O strategies

Three possible ways to feed data to workers.

### Strategy 1: one process reads, then distributes

```text
One process reads file -> loads data into memory -> sends chunks to workers
```

Pros:

- simple,
- controlled I/O.

Cons:

- one reader can become a bottleneck,
- memory pressure on one process.

### Strategy 2: one process reads into shared memory

```text
One process reads file -> shared memory -> workers access references
```

Pros:

- avoids duplicating data in every worker,
- can be efficient on one node.

Cons:

- shared memory is limited,
- may not scale well across many nodes.

### Strategy 3: workers read file locations in parallel

```text
Each worker gets file/chunk location -> workers perform parallel reads
```

Pros:

- can scale well on Lustre,
- uses parallel file system design.

Cons:

- can overload metadata servers if many small files are used,
- needs careful chunking and file layout.

---

## 10. Storage hierarchy on Pawsey/Setonix-style systems

A hierarchy from fastest/smallest to slowest/largest.

```text
RAM disk
NVMe / SSD temporary storage
Lustre /scratch
Object Store /acacia
Tape archive /banksia
```

### Practical meaning

| Layer | Example | Best use |
|---|---|---|
| RAM disk | `/tmp` or memory-backed temp area | very fast temporary intermediate files |
| NVMe / SSD | `#SBATCH --tmp=500G` | fast node-local scratch during a job |
| Lustre | `/scratch` | active project data and parallel I/O |
| Object store | `acacia` | larger object-style storage |
| Tape | `banksia` | long-term archive |

Important trade-off:

```text
Higher performance -> smaller, more temporary
Higher capacity/archive -> slower, cheaper, larger
```

For small projects, you usually need to choose the right storage layer manually.

For large projects, data may be migrated between layers by hierarchical storage management based on size and usage.

---

## 11. Git and version control

Git is a version control system used to:

- track changes,
- collaborate with others,
- recover previous versions,
- avoid losing work,
- move code between machines.

For HPC work, Git is useful because code can be moved to Setonix/Pawsey without copying random folders manually.

### Practical rule

> Put source code, scripts, small config files, and documentation in Git. Do not put huge datasets, binaries, or large output files in Git.

This is especially relevant for HPC assignments: keep your repository clean and avoid committing large executables, logs, temporary files, or generated data.

---

## 12. Passwordless SSH and SSH keys

Typing passwords repeatedly is slow and blocks automation.

Passwordless SSH helps with:

- Git clone/pull/push,
- automated data transfer,
- scripting,
- access between machines.

### SSH key files

| File | Meaning | Share? |
|---|---|---|
| `~/.ssh/id_rsa` | private key | Never share |
| `~/.ssh/id_rsa.pub` | public key | Safe to share |
| `~/.ssh/known_hosts` | list of known remote hosts | not usually manually shared |

### Setonix passphrase note

On Setonix, the SSH key itself can be protected by a passphrase.

This passphrase is:

- not your Pawsey password,
- not your GitHub password,
- used when your private key is accessed,
- useful for limiting damage if someone gets access to your account.

---

## 13. Code/command examples explained

### 13.1 Check whether you already have SSH keys

```bash
cd $HOME
ls -a .ssh/
```

Explanation:

- `cd $HOME` moves to your home directory.
- `ls -a .ssh/` lists all files in the `.ssh` directory.
- If the directory is empty or missing key files, you may need to generate a key.

---

### 13.2 Generate an SSH key on Setonix

```bash
ssh-keygen
```

Explanation:

- Creates a new SSH key pair.
- Usually creates:
  - private key: `~/.ssh/id_rsa`
  - public key: `~/.ssh/id_rsa.pub`
- On Setonix, you may be required to set a passphrase.

Important:

```text
Never share id_rsa.
Only share id_rsa.pub.
```

---

### 13.3 Print your public key

```bash
cat .ssh/id_rsa.pub
```

Explanation:

- Prints the public key to the terminal.
- Copy this output and paste it into your GitHub SSH keys page.
- This lets GitHub recognise your Setonix account when using SSH Git URLs.

---

### 13.4 Copy your laptop SSH key to Setonix

From Mac/Linux:

```bash
ssh-copy-id yourpawseyusername@setonix.pawsey.org.au
```

Explanation:

- Copies your local public key to Setonix.
- After this, your laptop can log into Setonix using SSH key authentication.
- You still type your Pawsey password once during setup.

---

### 13.5 Pull SSH keys from Setonix to a Mac/Linux laptop

```bash
cd ~/.ssh
scp yourpawseyusername@setonix.pawsey.org.au:~/.ssh/id_rsa* ./
```

Explanation:

- `scp` securely copies files from Setonix to your current laptop directory.
- `id_rsa*` matches both `id_rsa` and `id_rsa.pub`.

Caution:

- This copies the private key too.
- Only do this if you understand what you are doing and can keep the private key secure.
- Never upload or send your private key anywhere.

---

## 14. Create and clone a GitHub repository

### 14.1 Clone a repository on Setonix

```bash
cd /scratch/courses0100/$USER
git clone git@github.com:username/repository-name.git
```

Explanation:

- `cd /scratch/courses0100/$USER` moves into your course scratch directory.
- `git clone ...` downloads the repository onto Setonix.
- The `git@github.com:...` format uses SSH.


> Do not use the `https://` clone method if you want to write back to the repository easily.

For pushing changes, SSH is usually smoother once keys are configured.

---

### 14.2 Add a file, commit, and push

```bash
cd repository-name
echo "my first example!" >> example.txt
git add example.txt
git commit -m "Add first example file"
git push
```

Explanation line by line:

```bash
cd repository-name
```

Move into the cloned repository.

```bash
echo "my first example!" >> example.txt
```

Append text to `example.txt`. If the file does not exist, it is created.

```bash
git add example.txt
```

Stage the file. This tells Git that this file should be included in the next commit.

```bash
git commit -m "Add first example file"
```

Create a commit with a short message.

```bash
git push
```

Upload your commit to GitHub.

You may need to type your SSH key passphrase, not your GitHub password.

---

## 15. Git workflow from the lecture

```text
edit -> add -> commit -> push
```

### `git add`

Use frequently.

> `git add` stages selected changes for the next commit.

### `git commit`

Commit when you are happy with a meaningful feature or change.

Good commit messages explain:

- what changed,
- why it changed,
- any important new feature or fix.

### `git push`

Push when your future self or collaborators should be able to access the change from GitHub.

### `git pull`

Pull when there may be updates from:

- another user,
- another machine,
- or GitHub.

### `git checkout`

Used to switch branches or restore/check out files.

### `git merge`

Combines changes from different branches or versions.

Sometimes this causes conflicts that must be fixed manually.

---

## 16. Data structures and I/O performance

> Sequential reads are better than random reads.

This matters because disks and parallel file systems are much more efficient when data is read in large contiguous chunks.

### Example idea

If you need every 3rd entry, it may be faster to:

```text
read the whole block sequentially -> discard unwanted entries in memory
```

rather than:

```text
perform many small random reads
```

### Practical rules

- Stage data before processing if useful.
- Reorder data on disk to match your access pattern.
- If you cannot reorder the data, adapt your algorithm to the existing storage layout.
- Parallel writes are useful, but not always possible.
- Sometimes it is better for each worker to write a chunk, then combine chunks later.

---

## 17. Structured data activity: 3D array example

A 3D array stored in memory as:

```text
Azimuth, Elevation, Frequency
```

with C ordering:

```text
slow -> fast
Azimuth -> Elevation -> Frequency
```

This means frequency changes fastest in memory.

In C-style indexing, conceptually:

```c
array[az][el][freq]
```

Values with neighbouring `freq` are stored next to each other.

### Task

Produce a map averaged over frequency.

Mathematically:

```text
output[az][el] = average over freq of input[az][el][freq]
```

### Segmentation method 1: split by azimuth/elevation tiles

Each worker gets a block of `(az, el)` positions and loops over all frequencies.

Example:

```text
Worker 1: az 0-10, all el, all freq
Worker 2: az 11-20, all el, all freq
...
```

Performance:

- good locality,
- frequency loop is contiguous,
- fewer reduction problems,
- usually better for C-order storage.

### Segmentation method 2: split by frequency slices

Each worker gets some frequency channels.

Example:

```text
Worker 1: freq 0-10 for all az/el
Worker 2: freq 11-20 for all az/el
...
```

Performance:

- may cause strided memory access when walking over all az/el for a fixed frequency,
- requires a reduction step to combine partial sums from different workers,
- can create more communication or temporary output.

### Best interpretation

Because frequency is the fastest-changing index, averaging over frequency is naturally efficient when each worker reads contiguous frequency blocks for each `(az, el)` position.

So, splitting by azimuth/elevation tiles is often more I/O-friendly than splitting by frequency.

---

## 18. Example: WSClean

WSClean is used as a real scientific I/O example.

### Input

Radio astronomy visibility data:

```text
measurement set, around 10-60 GB
```

It contains:

- 1-2 large tables,
- many small files.

Data order:

```text
time / frequency / polarisation / baseline
```

### Processing

The workflow includes:

1. average over frequency, polarisation, and time,
2. grid by baseline,
3. apply FFT from `(u, v)` to `(l, m)`, meaning ground coordinates to sky coordinates.

### Output

```text
2D image, around 0.1 GB
FITS file = metadata header + image array
```

### Performance point

More than 75% of the time can be spent reading data.

This is the central lesson:

> For some real HPC/science workflows, reading and reordering data dominates the runtime more than the mathematical computation itself.

---

## 19. Interactive Setonix example

Commands to compare file reading from `/tmp` and `/scratch`.

### 19.1 Clone example code

```bash
cd /scratch/courses0100/$USER/
git clone https://github.com/nhurleywalker/hpc-course
```

Explanation:

- Go to your course scratch directory.
- Clone the example course repository.

This example uses HTTPS clone, which is okay if you are only reading/downloading the repository.

---

### 19.2 Request an interactive allocation

```bash
salloc -p work --time=01:00:00 --mem=10G --account=courses0100 --reservation=CurtinHPCcourse2026
```

Explanation:

- `salloc` requests an interactive job allocation.
- `-p work` selects the `work` partition.
- `--time=01:00:00` requests 1 hour.
- `--mem=10G` requests 10 GB of memory.
- `--account=courses0100` charges the course account.
- `--reservation=CurtinHPCcourse2026` uses the course reservation.

---

### 19.3 Use `/tmp` for temporary fast storage

```bash
cd /tmp
mkdir ${SLURM_JOB_ID}
cd ${SLURM_JOB_ID}
```

Explanation:

- Move to `/tmp`.
- Make a directory named after the Slurm job ID.
- Work inside that directory.

This prevents mixing your files with other jobs/users.

```text
On Setonix, /tmp == /cray/tmp
```

Also important:

```text
You do not really have 214 GB of usable space.
You requested 10 GB memory, and processes also need memory.
```

So do not assume `/tmp` is unlimited.

---

### 19.4 Load Python and NumPy modules

```bash
module load python/3.11.6
module load py-numpy/2.1.2
```

Explanation:

- Loads the correct Python module.
- Loads NumPy for the example script.

---

### 19.5 Run the file-read example

```bash
python /scratch/courses0100/$USER/hpc-course/example_file_read.py
```

```text
/tmp
/scratch
```

Purpose:

- compare performance between fast temporary storage and Lustre scratch storage,
- observe how storage location affects runtime.

---

### 19.6 Clean up `/tmp`

```bash
rm -rf ${SLURM_JOB_ID}/
```

Explanation:

- Removes the temporary job directory.
- Important because `/tmp` is shared and temporary.
- Always clean up after your job.

---

## 20. Playing nicely with other HPC users

HPC systems are shared.

Computing centres often apply quotas to:

- total file size,
- total number of files.

Many small files can be painful because of:

- striping overhead,
- metadata management overhead,
- file system load.

Practical advice:

- Avoid creating thousands/millions of tiny files if possible.
- Combine outputs into larger files when appropriate.
- Clean temporary files.
- Do not leave unnecessary data in `/tmp` or `/scratch`.
- Store long-term products in the correct storage layer.

---

## 21. Final lecture summary

Main takeaways:

1. Think about how data gets to your code and into memory.
2. I/O can be the bottleneck even if the CPU/GPU is fast.
3. Move code to the data, not huge data to your local machine.
4. Use storage layers correctly:
   - RAM disk / NVMe for fast temporary work,
   - `/scratch` for active HPC data,
   - object store or tape for larger/archival storage.
5. Use Lustre/parallel I/O carefully.
6. Sequential reads are better than random reads.
7. Restructure data or code so that access patterns match storage layout.
8. Avoid too many small files.
9. Use SSH keys for Git and automated workflows.
10. Use Git for version control and reproducible code management.

---

## 22. Quick cheat sheet

### Data movement

```text
Bad: huge data -> laptop -> process
Good: code -> HPC/data location -> results back
```

### Storage choice

```text
Need fastest temporary storage?  /tmp or NVMe
Need active project storage?     /scratch
Need large object storage?       acacia
Need archive?                    banksia tape
```

### Git basics

```bash
git clone git@github.com:username/repo.git
git add file
git commit -m "message"
git push
git pull
```

### SSH key basics

```bash
ssh-keygen
cat ~/.ssh/id_rsa.pub
```

Private key:

```text
~/.ssh/id_rsa  -> never share
```

Public key:

```text
~/.ssh/id_rsa.pub -> paste into GitHub SSH keys
```

### I/O performance rule

```text
Prefer large sequential reads/writes.
Avoid many small random reads/writes.
```

