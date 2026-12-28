# experiments/

Index of the experiments. The folders are copied into the cvw checkout by `scripts/install_into_cvw.sh`:
`experiments/xqnn/` becomes `tests/xqnn/` and `experiments/synthesis/` becomes `synthDC/`. So every command
below is run in the cvw checkout, in the path shown after the install (`$WALLY/tests/xqnn`, `$WALLY/synthDC`).

| Experiment | Where it is (here) | How to reproduce (in $WALLY) | Result |
|---|---|---|---|
| ISA verification (qmac8, qreq, ldpi, GEMM random) | `xqnn/src/benchmarks`, `xqnn/ext/qmac8.cc` | `make -C tests/xqnn` | `docs/EXPERIMENTS.md` section 1 |
| Spike profiling (21 layers, 37-op model, 7 configs) | `xqnn/scripts/profile_*.py` | `make -C tests/xqnn profile model_profile` | `results/processed/summary.md`, `model_summary.md` |
| Cache exploration | `xqnn/ext/cachesweep.cc`, `xqnn/scripts/cache_sweep.py` | `make -C tests/xqnn cache` | `results/processed/cache_summary.md` |
| ISA vs microarchitecture model | `xqnn/scripts/perf_model.py` | `python3 tests/xqnn/scripts/perf_model.py` | `results/processed/perf_model.md` |
| W8A16 | `xqnn/src/layer16.c`, `xqnn/scripts/w16*` | `make -C tests/xqnn w8a16 w8a16_real` | `docs/EXPERIMENTS.md` section 9 |
| RTL correctness (sanity, qmac8, ldpi, hwloop, layer) | `xqnn/rtl/` | `make -C tests/xqnn rtl_all` | PASS logs, see `docs/EXPERIMENTS.md` |
| RTL cycles / CPI (Verilator, CV-Wally) | `xqnn/rtl/`, `xqnn/scripts/rtl_bench.py` | `make -C tests/xqnn rtl_bench` | `results/rtl_layer.md` |
| Synthesis (area, Fmax, power) | `synthesis/` | `synthDC/README.md` | `docs/EXPERIMENTS.md`, `synth_summary.tsv` |
| Xqnn-only timing | `synthesis/xqnn_scripts/xqnn_timing.sh` | `synthDC/xqnn_scripts/README.md` | `xqnn_timing_summary.tsv` |
| Isolated W8A16 area | `synthesis/xqnn_scripts/run_w16_cost.sh` | `synthDC/xqnn_scripts/README.md` | `docs/EXPERIMENTS.md` (W16 cost) |

The full-model run does not fit in the 8 MB RTL memory, so RTL numbers are for one layer slice (see `docs/EXPERIMENTS.md`).
