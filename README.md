# PC-90261 · Opposite green crossings

Xinglang Zhang (Independent Researcher) and Zhiqing Cui (HKUST), equal contributions.

[Question #2551](https://github.com/OpenRSI-Foundation/physics-commons/issues/2551) · [Proof PDF](proof.pdf) · [Text and sources](submission/proof.md) · [Log](log.md) · [Selected timestamped research actions, drafts and output excerpts](trace/actions.jsonl)

**Partial result.** Wei's quarter bound holds for 1 ≤ n ≤ 1331, strictly below 0.249963 from n=2 to 1331. At n=1332 the block event is insufficient. For all scales R=o(m), m=2n−1, the probability of any two specified opposite-rim contacts within R steps of each other (one on each rim, locations not fixed, no connectivity required) is asymptotic to π/log(m/R). See the precise choice of rims and parity in the proof. This implies an obstruction for local certificates, not a large-size formula for the joint crossing probability.

### Reproduction

The finite inequality uses only [verify.cpp](submission/verify.cpp) with [blocks.hpp](submission/blocks.hpp), integer arithmetic and the analytic error proof. GCC 13.3.0, C++17 with 128-bit integers and assertions enabled:

```sh
g++ -O3 -std=c++17 -Wall -Wextra submission/verify.cpp -o verify
./verify
```

Optional independent checks (Python 3.12.3; NumPy 2.5.5 only for the numerical renewal check):

```sh
g++ -O3 -std=c++17 -Wall -Wextra submission/strips.cpp -o strips
./strips > strips.out
./verify --tables > blocks.out
cmp strips.out blocks.out
wc -l strips.out blocks.out
OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 python3 -IB submission/renewal.py strips.out
python3 -IBS submission/conditional.py
```

[Recorded output](check_output.txt). The last script verifies the conditioning counterexample separately. Build the PDF with Pandoc and TeX Live:

```sh
pandoc submission/proof.md -o proof.pdf -H style.tex -V geometry:margin=20mm -V papersize:a4 -V fontsize=11pt -V fontfamily:newtxtext -V colorlinks=true
```

OpenAI Codex (gpt-6.3-astra xhigh) assisted with research, derivation, verification, code and writing. Text and data: CC BY 4.0. Code: Apache-2.0. External materials retain their terms.
