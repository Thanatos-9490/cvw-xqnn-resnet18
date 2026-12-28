RTL (Verilator) GEMM kernel, layer op13, M=2, N=16, real ResNet-18 W8A8 data; output checked vs TFLite

| config | RTL config | mismatches | cycles | instret | CPI | cycle speedup vs B0 |
|---|---|---:|---:|---:|---:|---:|
| B0 | rv64imc | 0 | 371127 | 260188 | 1.426 | 1.00x |
| B1 | rv64imc | 0 | 159333 | 149685 | 1.064 | 2.33x |
| X0 | rv64imcx | 0 | 30054 | 22778 | 1.319 | 12.35x |
| X1 | rv64imcx | 0 | 25935 | 21249 | 1.221 | 14.31x |
| X2 | rv64imcx2 | 0 | 18971 | 14301 | 1.327 | 19.56x |
| X3 | rv64imcx | 0 | 13804 | 12544 | 1.100 | 26.89x |
| W16 | rv64imcx | 0 | 36950 | 29668 | 1.245 | 10.04x |
| X4 | rv64imcx2 | 0 | 16719 | 12015 | 1.392 | 22.20x |
