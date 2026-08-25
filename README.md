# ReLU over CKKS — sixteenth order, four levels

> **The winning approach of the
> [FHERMA ReLU challenge](https://fherma.io/challenges/6542c282100761da3b545c3e)'s
> depth-constrained track, published as the ReLUFunction component of
> [polycircuit](https://github.com/fairmath/polycircuit) (Apache-2.0)** —
> vendored in `solution/polycircuit/`, adapted to the FHERMA kernel contract.
> Answers [`relu` / `f64@1.0.0`](https://fherma.io/kernels/relu) on the FHERMA
> kernel catalogue.

max(0, x) for every element of an encrypted vector, x ∈ [−1, 1]. A
MILP-optimized 16th-order polynomial approximates the kink; its leading
coefficient is forced to the integer −54 so the x¹⁶ term can be folded in by
repeated subtraction instead of a depth-consuming multiplication — the whole
evaluation fits in four multiplicative levels, and 88.4% of a uniform grid
lands within 10⁻³ of the true ReLU.

```text
kernel relu<N: uint>(
    %xs: secret<tensor<N x f64>>,
) -> %r: secret<tensor<N x f64>>
```

## Layout

| | |
| --- | --- |
| [`solution/`](solution/) | the measured project: `solve.cpp` (the adaptation), `polycircuit/` (the vendored component), `config.jsonc` |
| [`solution/README.md`](solution/README.md) | the contract: what is measured, what is reviewed, how to run |

The vendored component departs from the published one in two recorded ways:
the coefficients ride as plaintext scalars (the kernel contract's run stage
holds no public key to encrypt them with), and the challenge's
validation-slot special cases are removed so the polynomial applies to every
slot uniformly. The mathematics is untouched.

## Running it

```sh
cd solution
docker run --rm -v "$PWD":/solution -w /solution fherma/openfhe:1.5.1 \
    sh -c "cmake -B build && cmake --build build -j && ./build/solution <point-dir>"
```

## License

Apache-2.0, as published in polycircuit.
