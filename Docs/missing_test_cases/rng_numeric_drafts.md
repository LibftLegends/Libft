# RNG distributions and split seeds tests awaiting verification

42 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

There are 37 distribution cases and five seed cases. The [six reference and mean tests](../../Test/Test/test_rng_distribution_coverage.cpp) now require finite results. The [odd-length split test](../../Test/Test/test_rng_stream_split.cpp) checks the prefix before a second call overwrites it. These seven changes do not add registrations.

| Checklist | Registration |
| --- | --- |
| [RDF-01](rng_distribution_followup.md) | [test_rng_gamma_pdf_zero_shape](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-02](rng_distribution_followup.md) | [test_rng_gamma_pdf_zero_scale](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-03](rng_distribution_followup.md) | [test_rng_gamma_pdf_negative](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-04](rng_distribution_followup.md) | [test_rng_gamma_pdf_unit_endpoint](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-05](rng_distribution_followup.md) | [test_rng_gamma_pdf_zero_endpoint](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-06](rng_distribution_followup.md) | [test_rng_gamma_pdf_near_zero](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-07](rng_distribution_followup.md) | [test_rng_gamma_pdf_infinity](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-08](rng_distribution_followup.md) | [test_rng_gamma_cdf_zero_shape](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-09](rng_distribution_followup.md) | [test_rng_gamma_cdf_zero_scale](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-10](rng_distribution_followup.md) | [test_rng_gamma_cdf_lower](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-11](rng_distribution_followup.md) | [test_rng_gamma_cdf_negative](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-12](rng_distribution_followup.md) | [test_rng_gamma_cdf_exponential](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-13](rng_distribution_followup.md) | [test_rng_gamma_cdf_infinity](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-14](rng_distribution_followup.md) | [test_rng_gamma_cdf_far_tail](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-15](rng_distribution_followup.md) | [test_rng_gamma_cdf_near_zero](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-16](rng_distribution_followup.md) | [test_rng_beta_pdf_zero_alpha](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-17](rng_distribution_followup.md) | [test_rng_beta_pdf_zero_beta](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-18](rng_distribution_followup.md) | [test_rng_beta_pdf_below](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-19](rng_distribution_followup.md) | [test_rng_beta_pdf_above](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-20](rng_distribution_followup.md) | [test_rng_beta_pdf_lower_finite](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-21](rng_distribution_followup.md) | [test_rng_beta_pdf_upper_finite](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-22](rng_distribution_followup.md) | [test_rng_beta_pdf_lower_zero](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-23](rng_distribution_followup.md) | [test_rng_beta_pdf_upper_zero](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-24](rng_distribution_followup.md) | [test_rng_beta_cdf_zero_alpha](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-25](rng_distribution_followup.md) | [test_rng_beta_cdf_zero_beta](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-26](rng_distribution_followup.md) | [test_rng_beta_cdf_lower](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-27](rng_distribution_followup.md) | [test_rng_beta_cdf_upper](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-28](rng_distribution_followup.md) | [test_rng_beta_cdf_below](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-29](rng_distribution_followup.md) | [test_rng_beta_cdf_above](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-30](rng_distribution_followup.md) | [test_rng_chi_squared_pdf_zero_degrees](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-31](rng_distribution_followup.md) | [test_rng_chi_squared_pdf_negative](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-32](rng_distribution_followup.md) | [test_rng_chi_squared_pdf_exponential](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-33](rng_distribution_followup.md) | [test_rng_chi_squared_pdf_singular](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-34](rng_distribution_followup.md) | [test_rng_chi_squared_cdf_zero_degrees](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-35](rng_distribution_followup.md) | [test_rng_chi_squared_cdf_lower](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-36](rng_distribution_followup.md) | [test_rng_chi_squared_cdf_infinity](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RDF-37](rng_distribution_followup.md) | [test_rng_chi_squared_cdf_far_tail](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RSS-01](rng_seed_split_followup.md) | [test_rng_split_missing_text_preserves_seed](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RSS-02](rng_seed_split_followup.md) | [test_rng_split_text_odd_sequence_guards](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RSS-03](rng_seed_split_followup.md) | [test_rng_split_empty_preserves_word](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RSS-04](rng_seed_split_followup.md) | [test_rng_split_empty_text_sequence](../../Test/Test/test_rng_numeric_boundaries.cpp) |
| [RSS-05](rng_seed_split_followup.md) | [test_rng_split_empty_missing_seed](../../Test/Test/test_rng_numeric_boundaries.cpp) |
