# Primordial

An interactive laboratory for computational abiogenesis and emergent digital life, inspired by [Computational Life (2024)](https://arxiv.org/abs/2406.19108).

## Run

Once GitHub Pages is enabled, open https://pboes.github.io/Primordial/ in a browser. Alternatively, open index.html locally on a desktop browser or serve the repository with a static HTTP server. The HTML embeds the WebAssembly engine; simulation runs entirely on the device in a Web Worker.

Press Start to begin. Tap or click the grid to inspect a cell. Select a visualization to explore operations, brackets, instruction density, changed bytes, neighbor similarity, genotype hashes, or raw bytes.

## Model

- Each cell holds 64 bytes. Randomly chosen pairs of cells are concatenated, interpreted as self-modifying BFF code and split back into two cells.
- Neighborhood size, output swapping (diffusion), mutation probability, execution budget and initial alphabet are configurable.
- The world uses periodic boundaries, asynchronous pair sampling with replacement, and an independent per-byte mutation probability applied after each reaction.
- One sweep corresponds to N/2 pair interactions, not a synchronous epoch.
- Executed instructions exclude data/no-ops. Both output cells inherit the operation count of their shared reaction. A high count alone is not evidence of replication.
- The snapshot export records the world and recent measurements, but not the RNG state; exact checkpoint/resume is not yet implemented.

This is an experimental variant, not a validated reproduction of the paper. No organisms are seeded. Emergence of replication is not guaranteed.

## Source

- index.html: standalone interface and embedded WebAssembly binary.
- src/primordial_engine.c: C interpreter and spatial simulation engine.

## Deployment

In repository Settings → Pages, choose Deploy from a branch, select main and /(root), then Save. No server or build step is required.

## Next steps

Validate behavior against the reference implementation, test on mobile devices, add deterministic checkpoint/resume and longitudinal experiment archives.

Reference: [CuBFF](https://github.com/paradigms-of-intelligence/cubff).
