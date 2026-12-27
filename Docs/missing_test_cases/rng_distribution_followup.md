# RNG density and cumulative distribution review

[RNG distributions and split seeds draft registrations](rng_numeric_drafts.md) are awaiting compilation and execution. The original audit follows.

The six functions in [RNG_distribution_functions.cpp](../../Modules/RNG/RNG_distribution_functions.cpp) evaluate gamma, beta and chi-squared densities and cumulative probabilities without consuming random draws. The [existing reference tests](../../Test/Test/test_rng_distribution_coverage.cpp) cover ordinary interior values. An additional body covers three singular densities and three CDF values. This review adds one registration per input and uses closed forms for numerical regressions.

## Gamma

| ID | Single call | Required outcome |
|---|---|---|
| RDF-01 | `rng_gamma_pdf(0, 1, 1)` | Zero from the invalid shape guard. |
| RDF-02 | `rng_gamma_pdf(2, 0, 1)` | Zero from the invalid scale guard. |
| RDF-03 | `rng_gamma_pdf(2, 1, -1)` | Zero below support. |
| RDF-04 | `rng_gamma_pdf(1, 2, 0)` | Exactly 0.5 at the shape-one endpoint. |
| RDF-05 | `rng_gamma_pdf(2, 1, 0)` | Exactly zero at the shape-greater-than-one endpoint. |
| RDF-06 | `rng_gamma_pdf(0.5, 1, 1e-14)` | A finite density matching `exp(-x) / sqrt(pi * x)` within relative tolerance `1e-10`. The current epsilon-based zero check returns the singular endpoint value. |
| RDF-07 | `rng_gamma_pdf(2, 1, +infinity)` | Exactly zero in the upper limit. |
| RDF-08 | `rng_gamma_cdf(0, 1, 1)` | Zero from the invalid shape guard. |
| RDF-09 | `rng_gamma_cdf(2, 0, 1)` | Zero from the invalid scale guard. |
| RDF-10 | `rng_gamma_cdf(2, 1, 0)` | Exactly zero at the lower support boundary. |
| RDF-11 | `rng_gamma_cdf(2, 1, -1)` | Exactly zero below support. |
| RDF-12 | `rng_gamma_cdf(1, 2, 1)` | A finite result within `1e-8` of `-expm1(-0.5)`, exercising a finite nonzero lower density in the integration path. |
| RDF-13 | `rng_gamma_cdf(2, 1, +infinity)` | Exactly one. Integration over an infinite interval currently produces nonfinite intermediate values. |
| RDF-14 | `rng_gamma_cdf(2, 1, 1e6)` | A finite result within `1e-12` of one. The closed form is `1 - (1 + x) * exp(-x)`. A capped uniform grid over this interval skips the density near its mode and makes the computed integral close to zero. |
| RDF-15 | `rng_gamma_cdf(0.5, 1, 1e-14)` | A strictly positive finite result within relative tolerance `0.02` of `erf(sqrt(x))`. The current epsilon check treats every integration point as the singular endpoint. |

## Beta

| ID | Single call | Required outcome |
|---|---|---|
| RDF-16 | `rng_beta_pdf(0, 1, 0.5)` | Zero from the invalid alpha guard. |
| RDF-17 | `rng_beta_pdf(1, 0, 0.5)` | Zero from the invalid beta guard. |
| RDF-18 | `rng_beta_pdf(0.5, 2, -0.5)` | Zero below support. The current code returns the singular density at zero. |
| RDF-19 | `rng_beta_pdf(2, 0.5, 1.5)` | Zero above support. The current code returns the singular density at one. |
| RDF-20 | `rng_beta_pdf(1, 3, 0)` | Exactly three at the finite, nonzero lower endpoint. |
| RDF-21 | `rng_beta_pdf(3, 1, 1)` | Exactly three at the finite, nonzero upper endpoint. |
| RDF-22 | `rng_beta_pdf(2, 3, 0)` | Exactly zero at the lower endpoint. |
| RDF-23 | `rng_beta_pdf(3, 2, 1)` | Exactly zero at the upper endpoint. |
| RDF-24 | `rng_beta_cdf(0, 1, 0.5)` | Zero from the invalid alpha guard. |
| RDF-25 | `rng_beta_cdf(1, 0, 0.5)` | Zero from the invalid beta guard. |
| RDF-26 | `rng_beta_cdf(2, 3, 0)` | Exactly zero at the lower endpoint. |
| RDF-27 | `rng_beta_cdf(2, 3, 1)` | Exactly one at the upper endpoint. |
| RDF-28 | `rng_beta_cdf(2, 3, -0.5)` | Exactly zero below support. |
| RDF-29 | `rng_beta_cdf(2, 3, 1.5)` | Exactly one above support. |

## Chi-squared

| ID | Single call | Required outcome |
|---|---|---|
| RDF-30 | `rng_chi_squared_pdf(0, 1)` | Zero from its degrees-of-freedom guard. |
| RDF-31 | `rng_chi_squared_pdf(2, -1)` | Zero below support through the wrapper. |
| RDF-32 | `rng_chi_squared_pdf(2, 0)` | Exactly 0.5 at the exponential special case. |
| RDF-33 | `rng_chi_squared_pdf(1, 0)` | Positive infinity at the singular lower endpoint. |
| RDF-34 | `rng_chi_squared_cdf(0, 1)` | Zero from its degrees-of-freedom guard. |
| RDF-35 | `rng_chi_squared_cdf(2, 0)` | Exactly zero at the lower endpoint. |
| RDF-36 | `rng_chi_squared_cdf(4, +infinity)` | Exactly one through the gamma wrapper. |
| RDF-37 | `rng_chi_squared_cdf(4, 1e6)` | A finite result within `1e-12` of one. The gamma scale is two, so the closed-form upper-tail term is `(1 + x / 2) * exp(-x / 2)`. |

## Existing test corrections

| ID | Existing FT_TEST | Required change |
|---|---|---|
| RDF-S01 | `test_rng_gamma_pdf_cdf_reference` | Require finite density and cumulative probability before checking both reference differences. NaN currently makes the failure comparisons false. |
| RDF-S02 | `test_rng_beta_pdf_cdf_reference` | Require finite density and cumulative probability before checking both differences. |
| RDF-S03 | `test_rng_chi_squared_pdf_cdf_reference` | Require finite density and cumulative probability before checking both differences. |
| RDF-S04 | `test_rng_gamma_sampling_mean` | Require finite accumulated mean before checking the tolerance. |
| RDF-S05 | `test_rng_beta_sampling_mean` | Require finite accumulated mean before checking the tolerance. |
| RDF-S06 | `test_rng_chi_squared_sampling_mean` | Require finite accumulated mean before checking the tolerance. |

The APIs do not document a sentinel for NaN observations or nonfinite distribution parameters. Keep those contract decisions open. The density and CDF cases using positive infinity as an observation apply the distribution's limiting value with valid finite parameters. Keep the existing seeded sequence and singular-endpoint assertions while correcting the numerical paths.

**37 ordinary cases and six existing-body corrections.** Static review only.
