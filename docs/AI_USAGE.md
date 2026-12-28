# AI usage

An AI coding assistant wrote most of the docs and assist coding in this repo under the
team's direction. 

How results are protected from AI error:

- Every number in `docs/EXPERIMENTS.md` comes from `experiments/xqnn/results/processed/summary.md`,
  which is generated from Spike output by `scripts/summarize.py`.
- Correctness is judged against an *external* reference (the TFLite interpreter
  with reference kernels), not against the AI's own code: `make layers`.
- The two instruction counters (PC histogram vs full -l trace) were cross-checked
  and the first disagreement (a symbol-range bug) was found and fixed before use.
- A negative control confirms the bit-exact check can fail.


