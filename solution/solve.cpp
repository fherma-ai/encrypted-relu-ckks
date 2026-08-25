// max(0, x) for every element, over CKKS.
//
// The circuit is the ReLUFunction component from fairmath/polycircuit
// (Apache-2.0) — the winning approach of the FHERMA ReLU challenge's
// depth-constrained track: a MILP-optimized 16th-order polynomial whose
// leading coefficient is the integer -54, folded in by repeated
// subtraction so the whole evaluation fits in four multiplicative levels.
// This file only adapts it to the four-function contract; the component's
// header records the two adaptations.
#include <utility>
#include <variant>

#include "solve.h"

#include "polycircuit/component/ReLUFunction/ReLUFunction.hpp"

void* solve_init(const fherma::Point& p, CryptoContext<DCRTPoly> cc) {
    return nullptr;
}

std::vector<Plaintext> solve_encoding(CryptoContext<DCRTPoly> cc,
                                      const fherma::Inputs& inp) {
    // The whole vector in one packing, slot i holding element i.
    std::vector<double> xs(inp.xs.data.begin(), inp.xs.data.end());
    return { cc->MakeCKKSPackedPlaintext(xs) };
}

std::vector<Ciphertext<DCRTPoly>> solve_run(
    void* state,
    CryptoContext<DCRTPoly> cc,
    const std::vector<Ciphertext<DCRTPoly>>& cts) {
    polycircuit::ReLUFunction<DCRTPoly> component(cc, cts[0]);
    auto answer = component.evaluate();
    return { std::get<Ciphertext<DCRTPoly>>(std::move(answer)) };
}

fherma::Outputs solve_decoding(const fherma::Point& p,
                               CryptoContext<DCRTPoly> cc,
                               const std::vector<Plaintext>& pts) {
    auto values = pts[0]->GetRealPackedValue();

    fherma::Outputs out;
    out.r.shape = { static_cast<int64_t>(p.N) };
    out.r.data.assign(values.begin(), values.begin() + p.N);
    return out;
}

void solve_free(void* state) {}
