#include "../test_internal.hpp"
#include "../../Modules/Observability/observability.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include <limits>
#include <cmath>
#include <clocale>
#include <cstdio>
#include <string>

namespace
{
struct histogram_output
{
    std::string bytes;
    int32_t calls = 0;
};

void capture_histogram(const char *chunk, void *data)
{
    histogram_output *output = static_cast<histogram_output *>(data);
    ++output->calls;
    output->bytes += chunk;
}

ft_bool same_binding(const ft_observability_histogram &left,
    const ft_observability_histogram &right)
{
    return (left.name == right.name && left.unit == right.unit
        && left.buckets == right.buckets && left.bucket_count == right.bucket_count
        && left.count == right.count && std::memcmp(&left.sum, &right.sum, sizeof(left.sum)) == 0);
}
}

// OBS-HG-01
FT_TEST(test_observability_histogram_null_target)
{
    ft_observability_histogram_bucket bucket{3, 7};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_initialize(ft_nullptr, "a", "s", &bucket, 1));
    FT_ASSERT_EQ(7U, bucket.count);
    return (1);
}

// OBS-HG-02
FT_TEST(test_observability_histogram_null_storage)
{
    ft_observability_histogram_bucket bucket{3, 7};
    ft_observability_histogram h{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, "a", "s", &bucket, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_record(&h, 2));
    const ft_observability_histogram prior = h;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_initialize(&h, "b", "ms", ft_nullptr, 1));
    FT_ASSERT_EQ(FT_TRUE, same_binding(h, prior));
    FT_ASSERT_EQ(1U, bucket.count);
    FT_ASSERT_EQ(3.0, bucket.upper_bound);
    return (1);
}

// OBS-HG-03
FT_TEST(test_observability_histogram_zero_capacity)
{
    ft_observability_histogram_bucket bucket{3, 7};
    ft_observability_histogram h{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, "a", "s", &bucket, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_record(&h, 2));
    const ft_observability_histogram prior = h;
    ft_observability_histogram_bucket candidate{5, 11};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_initialize(&h, "b", "ms", &candidate, 0));
    FT_ASSERT_EQ(FT_TRUE, same_binding(h, prior));
    FT_ASSERT_EQ(1U, bucket.count);
    FT_ASSERT_EQ(3.0, bucket.upper_bound);
    FT_ASSERT_EQ(11U, candidate.count);
    FT_ASSERT_EQ(5.0, candidate.upper_bound);
    return (1);
}

// OBS-HG-04
FT_TEST(test_observability_histogram_descending_rebind)
{
    ft_observability_histogram_bucket bucket{3, 7};
    ft_observability_histogram h{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, "a", "s", &bucket, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_record(&h, 2));
    const ft_observability_histogram prior = h;
    ft_observability_histogram_bucket candidate[] = {{1, 11}, {5, 12}, {4, 13}};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_initialize(&h, "b", "ms", candidate, 3));
    FT_ASSERT_EQ(FT_TRUE, same_binding(h, prior));
    FT_ASSERT_EQ(1U, bucket.count);
    FT_ASSERT_EQ(3.0, bucket.upper_bound);
    FT_ASSERT_EQ(11U, candidate[0].count);
    FT_ASSERT_EQ(1.0, candidate[0].upper_bound);
    FT_ASSERT_EQ(12U, candidate[1].count);
    FT_ASSERT_EQ(5.0, candidate[1].upper_bound);
    FT_ASSERT_EQ(13U, candidate[2].count);
    FT_ASSERT_EQ(4.0, candidate[2].upper_bound);
    return (1);
}

// OBS-HG-05
FT_TEST(test_observability_histogram_reset_seed)
{
    ft_observability_histogram h{};
    ft_observability_histogram_bucket pair[] = {{1, 5}, {4, 8}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, "b", "ms", pair, 2));
    FT_ASSERT_EQ(FT_TRUE, h.buckets == pair);
    FT_ASSERT_EQ(2U, h.bucket_count);
    FT_ASSERT_EQ(0U, h.count);
    FT_ASSERT_EQ(0.0, h.sum);
    FT_ASSERT_EQ(0U, pair[0].count);
    FT_ASSERT_EQ(0U, pair[1].count);
    return (1);
}

// OBS-HG-06
FT_TEST(test_observability_histogram_replace_storage)
{
    ft_observability_histogram_bucket bucket{3, 7};
    ft_observability_histogram h{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, "a", "s", &bucket, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_record(&h, 2));
    ft_observability_histogram_bucket pair[] = {{1, 5}, {4, 8}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, "b", "ms", pair, 2));
    FT_ASSERT_EQ(FT_TRUE, h.buckets == pair);
    FT_ASSERT_EQ(2U, h.bucket_count);
    FT_ASSERT_EQ(0U, h.count);
    FT_ASSERT_EQ(0.0, h.sum);
    FT_ASSERT_EQ(0U, pair[0].count);
    FT_ASSERT_EQ(0U, pair[1].count);
    FT_ASSERT_EQ(1U, bucket.count);
    return (1);
}

// OBS-HG-07
FT_TEST(test_observability_histogram_clear_null)
{
    observability_histogram_clear(ft_nullptr);
    return (1);
}

// OBS-HG-08
FT_TEST(test_observability_histogram_clear_missing_storage)
{
    ft_observability_histogram h{"b", "ms", ft_nullptr, 0, 3, 5};
    const ft_observability_histogram prior = h;
    observability_histogram_clear(&h);
    FT_ASSERT_EQ(FT_TRUE, same_binding(h, prior));
    return (1);
}

// OBS-HG-09
FT_TEST(test_observability_histogram_record_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_record(ft_nullptr, 1));
    return (1);
}

// OBS-HG-10
FT_TEST(test_observability_histogram_record_missing_storage)
{
    ft_observability_histogram h{};
    const ft_observability_histogram prior = h;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_record(&h, 1));
    FT_ASSERT_EQ(FT_TRUE, same_binding(h, prior));
    return (1);
}

// OBS-HG-11
FT_TEST(test_observability_histogram_record_zero_capacity)
{
    ft_observability_histogram_bucket bucket{3, 7};
    ft_observability_histogram h{"b", "ms", ft_nullptr, 0, 3, 5};
    h.buckets = &bucket;
    const ft_observability_histogram prior = h;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_record(&h, 1));
    FT_ASSERT_EQ(FT_TRUE, same_binding(h, prior));
    FT_ASSERT_EQ(7U, bucket.count);
    return (1);
}

// OBS-HG-12
FT_TEST(test_observability_histogram_negative_infinity)
{
    ft_observability_histogram h{};
    ft_observability_histogram_bucket pair[] = {{1, 5}, {4, 8}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, "b", "ms", pair, 2));
    const double value = -std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_record(&h, value));
    FT_ASSERT_EQ(1U, h.count);
    FT_ASSERT_EQ(FT_TRUE, std::isinf(h.sum) && std::signbit(h.sum));
    FT_ASSERT_EQ(1U, pair[0].count);
    FT_ASSERT_EQ(1U, pair[1].count);
    return (1);
}

// OBS-HG-13
FT_TEST(test_observability_histogram_record_after_clear)
{
    ft_observability_histogram h{};
    ft_observability_histogram_bucket pair[] = {{1, 5}, {4, 8}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, "b", "ms", pair, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_record(&h, 1));
    observability_histogram_clear(&h);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_record(&h, 3));
    FT_ASSERT_EQ(1U, h.count);
    FT_ASSERT_EQ(3.0, h.sum);
    FT_ASSERT_EQ(0U, pair[0].count);
    FT_ASSERT_EQ(1U, pair[1].count);
    return (1);
}

// OBS-HG-14
FT_TEST(test_observability_histogram_text_null_input)
{
    histogram_output output;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_export_text(ft_nullptr, capture_histogram, &output));
    FT_ASSERT_EQ(0, output.calls);
    return (1);
}

// OBS-HG-15
FT_TEST(test_observability_histogram_text_missing_storage)
{
    ft_observability_histogram h{"b", "ms", ft_nullptr, 1, 3, 5};
    histogram_output output;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_export_text(&h, capture_histogram, &output));
    FT_ASSERT_EQ(0, output.calls);
    return (1);
}

// OBS-HG-16
FT_TEST(test_observability_histogram_text_zero_count)
{
    ft_observability_histogram_bucket bucket{3, 7};
    ft_observability_histogram h{"b", "ms", ft_nullptr, 0, 3, 5};
    h.buckets = &bucket;
    histogram_output output;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_export_text(&h, capture_histogram, &output));
    FT_ASSERT_EQ(0, output.calls);
    return (1);
}

// OBS-HG-17
FT_TEST(test_observability_histogram_text_null_exporter)
{
    ft_observability_histogram_bucket bucket{3, 7};
    ft_observability_histogram h{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, "a", "s", &bucket, 1));
    histogram_output output;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_export_text(&h, ft_nullptr, &output));
    FT_ASSERT_EQ(0, output.calls);
    return (1);
}

// OBS-HG-18
FT_TEST(test_observability_histogram_json_null_input)
{
    histogram_output output;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_export_json(ft_nullptr, capture_histogram, &output));
    FT_ASSERT_EQ(0, output.calls);
    return (1);
}

// OBS-HG-19
FT_TEST(test_observability_histogram_json_missing_storage)
{
    ft_observability_histogram h{"b", "ms", ft_nullptr, 1, 3, 5};
    histogram_output output;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_export_json(&h, capture_histogram, &output));
    FT_ASSERT_EQ(0, output.calls);
    return (1);
}

// OBS-HG-20
FT_TEST(test_observability_histogram_json_zero_count)
{
    ft_observability_histogram_bucket bucket{3, 7};
    ft_observability_histogram h{"b", "ms", ft_nullptr, 0, 3, 5};
    h.buckets = &bucket;
    histogram_output output;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_export_json(&h, capture_histogram, &output));
    FT_ASSERT_EQ(0, output.calls);
    return (1);
}

// OBS-HG-21
FT_TEST(test_observability_histogram_json_null_exporter)
{
    ft_observability_histogram_bucket bucket{3, 7};
    ft_observability_histogram h{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, "a", "s", &bucket, 1));
    histogram_output output;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, observability_histogram_export_json(&h, ft_nullptr, &output));
    FT_ASSERT_EQ(0, output.calls);
    return (1);
}

// OBS-HG-22
FT_TEST(test_observability_histogram_text_null_name)
{
    ft_observability_histogram_bucket bucket{3, 7};
    ft_observability_histogram h{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, ft_nullptr, "s", &bucket, 1));
    histogram_output output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_export_text(&h, capture_histogram, &output));
    FT_ASSERT_EQ(FT_TRUE, output.bytes == R"(name= unit=s count=0 sum=0 buckets=[{le=3,count=0}])");
    return (1);
}

// OBS-HG-23
FT_TEST(test_observability_histogram_text_null_unit)
{
    ft_observability_histogram_bucket bucket{3, 7};
    ft_observability_histogram h{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, "a", ft_nullptr, &bucket, 1));
    histogram_output output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_export_text(&h, capture_histogram, &output));
    FT_ASSERT_EQ(FT_TRUE, output.bytes == R"(name=a unit= count=0 sum=0 buckets=[{le=3,count=0}])");
    return (1);
}

// OBS-HG-24
FT_TEST(test_observability_histogram_json_null_name)
{
    ft_observability_histogram_bucket bucket{3, 7};
    ft_observability_histogram h{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, ft_nullptr, "s", &bucket, 1));
    histogram_output output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_export_json(&h, capture_histogram, &output));
    FT_ASSERT_EQ(FT_TRUE, output.bytes == R"({"name":"","unit":"s","count":0,"sum":0,"buckets":[{"upper_bound":3,"count":0}]})");
    return (1);
}

#ifdef _WIN32

// OBS-HG-25
FT_TEST(test_observability_histogram_json_comma_locale)
{
    ft_observability_histogram_bucket bucket{2.5, 0};
    ft_observability_histogram h{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&h, "a", "s", &bucket, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_record(&h, 1.25));
    histogram_output output;
    const std::string saved = std::setlocale(LC_NUMERIC, ft_nullptr);
    const int32_t mode = _configthreadlocale(_ENABLE_PER_THREAD_LOCALE);
    FT_ASSERT_EQ(FT_TRUE, mode != -1);
    const ft_bool selected = std::setlocale(LC_NUMERIC, "German_Germany.1252") != ft_nullptr;
    char check[16]{};
    std::snprintf(check, sizeof(check), "%.2f", h.sum);
    const int32_t status = observability_histogram_export_json(&h, capture_histogram, &output);
    const ft_bool restored = std::setlocale(LC_NUMERIC, saved.c_str()) != ft_nullptr;
    const int32_t previous = _configthreadlocale(mode);
    FT_ASSERT_EQ(FT_TRUE, restored && previous != -1);
    FT_ASSERT_EQ(FT_TRUE, selected && std::strcmp(check, "1,25") == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, output.bytes == R"({"name":"a","unit":"s","count":1,"sum":1.25,"buckets":[{"upper_bound":2.5,"count":1}]})");
    return (1);
}
#endif

FT_TEST(test_observability_histogram_json_finite_precision_and_exponents)
{
    ft_observability_histogram_bucket buckets[] = {{-1.25, 0U}, {0.1, 0U},
        {1e+20, 0U}, {std::numeric_limits<double>::infinity(), 0U}};
    ft_observability_histogram histogram = {};
    histogram_output output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&histogram,
        "duration", "s", buckets, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_record(&histogram, -0.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_export_json(&histogram,
        capture_histogram, &output));
    FT_ASSERT(output.bytes == R"({"name":"duration","unit":"s","count":1,"sum":0,"buckets":[)"
        R"({"upper_bound":-1.25,"count":0},{"upper_bound":0.10000000000000001,"count":1},)"
        R"({"upper_bound":1e+20,"count":1},{"upper_bound":null,"count":1}]})");
    return (1);
}

#ifndef _WIN32
FT_TEST(test_observability_histogram_json_numeric_locale)
{
    ft_observability_histogram_bucket bucket = {2.5, 0U};
    ft_observability_histogram histogram = {};
    histogram_output output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_initialize(&histogram,
        "duration", "s", &bucket, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_histogram_record(&histogram, -1.25));
    const std::string saved = std::setlocale(LC_NUMERIC, nullptr);
    const char *locales[] = {"ru_RU.UTF-8", "de_DE.UTF-8", "fr_FR.UTF-8", "C"};
    ft_size_t index = 0U;

    while (index < sizeof(locales) / sizeof(locales[0]))
    {
        if (std::setlocale(LC_NUMERIC, locales[index]) != nullptr)
            break ;
        ++index;
    }
    const int32_t result = observability_histogram_export_json(&histogram,
        capture_histogram, &output);
    const ft_bool restored = std::setlocale(LC_NUMERIC, saved.c_str()) != nullptr;

    FT_ASSERT(restored);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT(output.bytes == R"({"name":"duration","unit":"s","count":1,"sum":-1.25,)"
        R"("buckets":[{"upper_bound":2.5,"count":1}]})");
    return (1);
}
#endif
