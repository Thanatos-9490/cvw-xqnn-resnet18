# RUN.md - how to set up and run the RV64IMC Xqnn project

This repository contains only the files changed or added on top of the stock CV-Wally core
(core-v-wally, https://github.com/openhwfoundation/cvw). The project is run **inside a CV-Wally checkout**,
because the RTL, configs and tests use the cvw directory layout.

## 1. Setup (once)

```bash
# 1a. Get the stock CV-Wally core (with submodules) and its tools
git clone --recurse-submodules https://github.com/openhwfoundation/cvw.git ~/cvw
cd ~/cvw
# follow the cvw README to install the tool chain (Verilator, RISC-V GCC, Spike, uv, ...)
# and set RISCV (default: ~/riscv or /opt/riscv)

# 1b. Copy this project on top of cvw (overwrites the files that differ)
bash ~/ee6455_final_term_prj/scripts/install_into_cvw.sh ~/cvw
```

`install_into_cvw.sh` maps the folders of this repository to the cvw layout:

| This repository | Copied to (in cvw) |
|---|---|
| `src/` (RTL, `cvw.sv`, `xqnn.sv`) | `src/` |
| `src/config/` | `config/` |
| `src/testbench/testbench.sv` | `testbench/testbench.sv` |
| `experiments/xqnn/` | `tests/xqnn/` |
| `experiments/synthesis/` | `synthDC/` |
| `scripts/parseHPMC.py` | `bin/parseHPMC.py` |

## 2. Environment (every new terminal)

```bash
conda activate aca_term_prj          # Python env; TensorFlow 2.15 is needed only for model export/quantization
cd ~/cvw
source ./setup.sh                    # sets WALLY to THIS cvw checkout and adds bin/ to PATH
echo $WALLY                          # must print the path of your cvw checkout
```

If `WALLY` points to another checkout, run `source ./setup.sh` again in the cvw directory.

## 3. Spike: ISA verification and W8A8 / W8A16 (no TensorFlow needed)

```bash
cd $WALLY/tests/xqnn
make -j                  # all checks: host, Spike W8A8, Spike W8A16
make -j w8a8             # only the W8A8 checks
make -j w8a16            # only the W8A16 checks
```

Profiling (optional, slower):

```bash
make profile            # per-layer instruction profile, B0/B1/X0/X1
make model_profile      # whole-model profile
make micro              # dot-product microbenchmark
make test_cache         # cache simulator tests
make cache              # cache sweep (~10 min)
python3 scripts/summarize.py ; python3 scripts/summarize_model.py
python3 scripts/perf_model.py ; python3 scripts/cache_summary.py ; python3 scripts/make_figures.py
python3 scripts/instret_check.py        # instret cross-check (~3 min)
```

Re-export of the models (needs TensorFlow, `conda activate aca_term_prj`, run from `tests/xqnn`):

```bash
python scripts/export_layers.py && python scripts/export_model.py     # W8A8
python scripts/export_layers_w8a16.py                                 # W8A16 layers (gen16/)
```

## 4. RTL (Verilator, CV-Wally)

```bash
cd $WALLY
make -C tests/xqnn rtl_all            # all RTL tests: sanity, xqnn, ldpi, hwloop, spike, layer
make -C tests/xqnn rtl_sanity         # rv64imc baseline sanity check
make -C tests/xqnn rtl_xqnn           # rv64imcx: qmac8/qreq test
make -C tests/xqnn rtl_ldpi           # rv64imcx2: post-increment 64-bit load test
make -C tests/xqnn rtl_hwloop         # rv64imcx2: hardware loop (qlp.setup) directed test
make -C tests/xqnn rtl_spike          # Spike cross-check for xqnn + ldpi
make -C tests/xqnn rtl_layer          # B0/B1/X0/X1/X2/X3/W16/X4 kernels on one layer slice (correctness)
make -C tests/xqnn rtl_bench          # cycles/instret/CPI table -> tests/xqnn/results/rtl_layer.md
```

The RTL Makefile finds `WALLY` automatically (two levels above `tests/xqnn`). If needed, override with
`make -C tests/xqnn rtl_all WALLY=$WALLY`.

## 5. Synthesis (Synopsys DC, SAED32)

Requires Synopsys Design Compiler and the SAED32 libraries (`SAED32` environment variable). Without them only the
reports in `results/` can be inspected.

```bash
cd $WALLY && make deriv                          # once: generates config/deriv/syn_rv64imc{,x,x2}
cd $WALLY/synthDC
for C in syn_rv64imc syn_rv64imcx syn_rv64imcx2; do
  make synth DESIGN=wallypipelinedcore CONFIG=$C TECH=saed32psyn FREQ=40 USESRAM=0 MAXOPT=0 MAXCORES=4 SAIFPOWER=0
done
bash scripts/extract_synth_summary.sh > synth_summary.tsv
```

Xqnn-specific timing (reads existing `.ddc` files, no re-synthesis):

```bash
cd $WALLY/synthDC/xqnn_scripts
./xqnn_timing.sh
./xqnn_timing_summary.sh
```

## 6. Stock CV-Wally regression (optional)

```bash
cd $WALLY
git submodule update --init addins/riscv-arch-test
regression-wally --dryrun
regression-wally
```

Or use `scripts/run_regression.sh` (it activates the conda environment and runs `setup.sh` for you).

## 7. Known problems

- `make: *** No targets specified and no makefile found` (in `regression-wally`): `WALLY` points to another checkout.
  Run `source ./setup.sh` in your cvw directory.
- `Verilator PINMISSING: ... PtrW`: fixed in `src/ieu/ieu.sv` (the `PtrW` port is connected).
- Stock regression status: see `docs/EXPERIMENTS.md`.

## 8. Where things are

- Design and ISA: `docs/DESIGN.md`
- Measurements and status: `docs/EXPERIMENTS.md`
- AI tool usage: `docs/AI_USAGE.md`
- Result tables: `results/` (see `results/README.md`)
- Experiment index: `experiments/README.md`

## 1. Spike, W8A8 and W8A16 (no TensorFlow needed)

```bash
cd tests/xqnn
make -j                  # all checks: host, Spike W8A8, Spike W8A16 (w8a8 first, then w8a16)
make -j w8a8             # only the W8A8 checks (9 configs)
make -j w8a16            # only the W8A16 checks (w8a16_sext + w8a16_real)
```

`make -j` log is the source of the results in `EXPERIMENTS.md`, section 12. It does not print a final exit code
line; check the individual `exit=` lines.

Profiling and figures (slower, optional):

```bash
make profile            # per-layer instruction profile, B0/B1/X0/X1
make model_profile      # whole-model profile
make micro              # dot-product microbenchmark
make test_cache         # cache simulator tests
make cache              # cache sweep (~10 min)
python3 scripts/summarize.py ; python3 scripts/summarize_model.py
python3 scripts/perf_model.py ; python3 scripts/cache_summary.py ; python3 scripts/make_figures.py
python3 scripts/instret_check.py        # instret cross-check (~3 min)
```

Re-export of the models (needs TensorFlow, `conda activate aca_term_prj`):

```bash
python scripts/export_layers.py && python scripts/export_model.py     # W8A8
python scripts/export_layers_w8a16.py                                 # W8A16 layers (gen16/)
```

## 2. RTL (Verilator, CV-Wally)

RTL tests for Xqnn extension, including the new hardware loop (qlp.setup) instruction on rv64imcx2:

```bash
cd tests/xqnn
make rtl_all             # all RTL tests: sanity, xqnn, ldpi, hwloop, spike, layer
make rtl_sanity          # rv64imc baseline sanity check
make rtl_xqnn            # rv64imcx: qmac8/qreq test with directed + random vectors
make rtl_ldpi            # rv64imcx2: post-increment 64-bit load test
make rtl_hwloop          # rv64imcx2: hardware loop (qlp.setup) directed test, 10 cases
make rtl_spike           # Spike ISA extension cross-check for xqnn + ldpi
make rtl_layer           # B0/B1/X0/X1/X2/X3/W16/X4 kernels on op13 layer slice (correctness)
make rtl_bench           # cycles/instret/CPI table incl. X4 (hwloop) -> results/rtl_layer.md
make rtl_loopmicro       # branch predictor 
# rtl_bench needs absolute paths when run by hand: python3 scripts/rtl_bench.py $WALLY $(pwd) op13 16
```

**Note:** From the project root, run `make -C tests/xqnn rtl_all` with no extra arguments (WALLY is auto-detected).  
If `setup.sh` has pointed `$WALLY` elsewhere, override: `make -C tests/xqnn rtl_all WALLY=$(pwd)`.

`rtl_bench` uses defaults `LAYER=op13 SLICE_N=16`. Results in `tests/xqnn/results/rtl_layer.md`.
Hardware-loop log: `make rtl_hwloop > results/raw/rtl_hwloop.log 2>&1` (tests/xqnn).

## 3. Synthesis (Synopsys DC, SAED32)

`syn_rv64imcx2` includes the hardware loop (`XQNN_HWLOOP_SUPPORTED=1`, inherited via `config/deriv/syn_rv64imcx2`).


Reported configs are the `syn_*` configs, generated from `config/derivlist.txt`. Run from the repo root:

```bash
cd $WALLY && make deriv                            # once: generates config/deriv/syn_rv64imc{,x,x2}
cd $WALLY/synthDC
for C in syn_rv64imc syn_rv64imcx syn_rv64imcx2; do
  make synth DESIGN=wallypipelinedcore CONFIG=$C TECH=saed32psyn FREQ=40 USESRAM=0 MAXOPT=0 MAXCORES=4 SAIFPOWER=0   # run 1
  make synth DESIGN=wallypipelinedcore CONFIG=$C TECH=saed32psyn FREQ=50 USESRAM=0 MAXOPT=0 MAXCORES=4 SAIFPOWER=0   # run 2
  make synth DESIGN=wallypipelinedcore CONFIG=$C TECH=saed32psyn FREQ=50 USESRAM=0 MAXOPT=1 MAXCORES=4 SAIFPOWER=0   # run 3
done
bash scripts/extract_synth_summary.sh > synth_summary.tsv
```

Xqnn-specific analysis (reads existing `.ddc`, no re-synthesis unless noted):

```bash
cd $WALLY/synthDC/xqnn_scripts
./xqnn_timing.sh                 # Xqnn unit timing paths of existing runs
./xqnn_timing_summary.sh
./run_w16_cost.sh                # RE-SYNTHESIZES syn_rv64imcx with XQNN_NO_W16=1 (W8A16 cost)
./w16_cost_compare.sh
```



## 4. Regression of stock CV-Wally (riscv-arch-test, coverage)

```bash
cd $WALLY
git submodule update --init addins/riscv-arch-test   # needed once
regression-wally --dryrun
regression-wally                                      # needs the Python/uv environment; see EXPERIMENTS.md, section 12
```

Status: not passing in the current environment (see `EXPERIMENTS.md`, section 12).

## 5. Known failure and fix

- `make: *** No targets specified and no makefile found` (in `regression-wally`): `WALLY` points to
  another checkout. Run `source ./setup.sh` in this repo.
- `Verilator PINMISSING: ... PtrW`: fixed in `src/ieu/ieu.sv` (the `PtrW` port is connected).
