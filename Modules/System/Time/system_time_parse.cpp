#include "time.hpp"
#include "../Compatebility/compatebility_internal.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Basic/basic.hpp"
#include <ctime>
#include <sstream>
#include <iomanip>
#include <limits>
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

static ft_bool is_leap_year(int32_t year)
{
    if (year % 4 != 0)
        return (FT_FALSE);
    if (year % 100 != 0)
        return (FT_TRUE);
    if (year % 400 != 0)
        return (FT_FALSE);
    return (FT_TRUE);
}

static int32_t get_days_in_month(int32_t year, int32_t month)
{
    constexpr int32_t MONTH_DAYS[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap_year(year))
        return (29);
    return (MONTH_DAYS[month - 1]);
}

static ft_bool time_read_timestamp_digits(const char *&cursor, uint32_t count,
    int32_t &value)
{
    value = 0;
    while (count != 0U)
    {
        if (*cursor < '0' || *cursor > '9')
            return (FT_FALSE);
        value = value * 10 + (*cursor - '0');
        ++cursor;
        --count;
    }
    return (FT_TRUE);
}

static ft_bool time_parse_timestamp_offset(const char *cursor, ft_bool require_rfc3339,
    int32_t &offset_minutes)
{
    if (require_rfc3339 == FT_TRUE)
        return (*cursor != 'z' && time_parse_timezone_offset(cursor, &offset_minutes));
    if ((*cursor == 'Z' || *cursor == 'z') && cursor[1] == '\0')
    {
        offset_minutes = 0;
        return (FT_TRUE);
    }
    if (*cursor != '+' && *cursor != '-')
        return (FT_FALSE);
    const ft_bool negative = *cursor++ == '-';
    int32_t hours;
    int32_t minutes = 0;
    if (!time_read_timestamp_digits(cursor, 2U, hours))
        return (FT_FALSE);
    if (*cursor != '\0')
    {
        if (*cursor == ':')
            ++cursor;
        if (!time_read_timestamp_digits(cursor, 2U, minutes))
            return (FT_FALSE);
    }
    if (*cursor != '\0' || hours > 23 || minutes > 59)
        return (FT_FALSE);
    offset_minutes = hours * 60 + minutes;
    if (negative == FT_TRUE)
        offset_minutes = -offset_minutes;
    return (FT_TRUE);
}

static ft_bool time_parse_timestamp(const char *input, std::tm *time_output,
    t_time *timestamp_output, ft_bool require_rfc3339_offset)
{
    if (input == ft_nullptr)
        return (FT_FALSE);
    int32_t year;
    int32_t month;
    int32_t day;
    int32_t hours;
    int32_t minutes;
    int32_t seconds;
    const char *cursor = input;
    if (!time_read_timestamp_digits(cursor, 4U, year) || *cursor++ != '-'
        || !time_read_timestamp_digits(cursor, 2U, month) || *cursor++ != '-'
        || !time_read_timestamp_digits(cursor, 2U, day) || *cursor++ != 'T'
        || !time_read_timestamp_digits(cursor, 2U, hours) || *cursor++ != ':'
        || !time_read_timestamp_digits(cursor, 2U, minutes) || *cursor++ != ':'
        || !time_read_timestamp_digits(cursor, 2U, seconds))
        return (FT_FALSE);
    if (month < 1 || month > 12 || day < 1 || day > get_days_in_month(year, month)
        || hours > 23 || minutes > 59 || seconds > 60)
        return (FT_FALSE);
    int32_t offset_minutes;
    if (!time_parse_timestamp_offset(cursor, require_rfc3339_offset, offset_minutes))
        return (FT_FALSE);
    std::tm parsed_time{};
    parsed_time.tm_year = year - 1900;
    parsed_time.tm_mon = month - 1;
    parsed_time.tm_mday = day;
    parsed_time.tm_hour = hours;
    parsed_time.tm_min = minutes;
    parsed_time.tm_sec = seconds;
    const std::time_t epoch = cmp_timegm(&parsed_time);
    if (epoch == static_cast<std::time_t>(-1))
        return (FT_FALSE);
    const __int128 adjusted = static_cast<__int128>(epoch) - offset_minutes * 60;
    if (adjusted < std::numeric_limits<std::time_t>::min()
        || adjusted > std::numeric_limits<std::time_t>::max())
        return (FT_FALSE);
    const std::time_t adjusted_epoch = static_cast<std::time_t>(adjusted);
    if (time_output != ft_nullptr)
    {
        std::tm utc_time;
        if (cmp_gmtime(&adjusted_epoch, &utc_time) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        *time_output = utc_time;
    }
    if (timestamp_output != ft_nullptr)
        *timestamp_output = adjusted_epoch;
    return (FT_TRUE);
}

ft_bool time_parse_iso8601(const char *input, std::tm *time_output,
    t_time *timestamp_output)
{
    return (time_parse_timestamp(input, time_output, timestamp_output, FT_FALSE));
}

ft_bool time_parse_rfc3339(const char *input, std::tm *time_output,
    t_time *timestamp_output)
{
    return (time_parse_timestamp(input, time_output, timestamp_output, FT_TRUE));
}

ft_bool    time_parse_timezone_offset(const char *string_input, int32_t *offset_minutes)
{
    int32_t sign_multiplier;
    int32_t offset_hours;
    int32_t offset_minutes_part;

    if (!string_input || !offset_minutes)
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    if ((string_input[0] == 'Z' || string_input[0] == 'z') && string_input[1] == '\0')
    {
        *offset_minutes = 0;
        (void)(FT_ERR_SUCCESS);
        return (FT_TRUE);
    }
    if (string_input[0] != '+' && string_input[0] != '-')
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    if (string_input[1] < '0' || string_input[1] > '9')
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    if (string_input[2] < '0' || string_input[2] > '9')
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    if (string_input[3] != ':')
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    if (string_input[4] < '0' || string_input[4] > '9')
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    if (string_input[5] < '0' || string_input[5] > '9')
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    if (string_input[6] != '\0')
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    sign_multiplier = 1;
    if (string_input[0] == '-')
        sign_multiplier = -1;
    offset_hours = ((string_input[1] - '0') * 10) + (string_input[2] - '0');
    offset_minutes_part = ((string_input[4] - '0') * 10) + (string_input[5] - '0');
    if (offset_hours < 0 || offset_hours > 23)
    {
        (void)(FT_ERR_OUT_OF_RANGE);
        return (FT_FALSE);
    }
    if (offset_minutes_part < 0 || offset_minutes_part > 59)
    {
        (void)(FT_ERR_OUT_OF_RANGE);
        return (FT_FALSE);
    }
    *offset_minutes = sign_multiplier * ((offset_hours * 60) + offset_minutes_part);
    (void)(FT_ERR_SUCCESS);
    return (FT_TRUE);
}

static ft_bool time_parse_duration_add_magnitude(uint64_t current_total, uint64_t component, uint64_t *next_total)
{
    uint64_t limit_magnitude;

    if (!next_total)
        return (FT_FALSE);
    limit_magnitude = static_cast<uint64_t>(std::numeric_limits<int64_t>::max());
    limit_magnitude += UINT64_C(1);
    if (component > limit_magnitude)
        return (FT_FALSE);
    if (current_total > limit_magnitude - component)
        return (FT_FALSE);
    *next_total = current_total + component;
    return (FT_TRUE);
}

static ft_bool time_parse_duration_read_number(const char *string_input, ft_size_t *index, uint64_t *value_output)
{
    uint64_t value;
    ft_bool saw_digit;
    int32_t digit;

    if (!string_input || !index || !value_output)
        return (FT_FALSE);
    value = 0;
    saw_digit = FT_FALSE;
    while (string_input[*index] >= '0' && string_input[*index] <= '9')
    {
        digit = string_input[*index] - '0';
        if (value > (std::numeric_limits<uint64_t>::max() - static_cast<uint64_t>(digit)) / UINT64_C(10))
            return (FT_FALSE);
        value = (value * UINT64_C(10)) + static_cast<uint64_t>(digit);
        *index += 1;
        saw_digit = FT_TRUE;
    }
    if (!saw_digit)
        return (FT_FALSE);
    *value_output = value;
    return (FT_TRUE);
}

static ft_bool time_parse_duration_read_fraction(const char *string_input, ft_size_t *index, uint64_t *fraction_milliseconds)
{
    uint64_t fraction_value;
    uint64_t fraction_scale;
    ft_bool saw_digit;
    int32_t digit;

    if (!string_input || !index || !fraction_milliseconds)
        return (FT_FALSE);
    if (string_input[*index] != '.')
    {
        *fraction_milliseconds = 0;
        return (FT_TRUE);
    }
    *index += 1;
    fraction_value = 0;
    fraction_scale = UINT64_C(100);
    saw_digit = FT_FALSE;
    while (string_input[*index] >= '0' && string_input[*index] <= '9')
    {
        digit = string_input[*index] - '0';
        if (saw_digit && fraction_scale > 0)
        {
            fraction_value += static_cast<uint64_t>(digit) * fraction_scale;
            fraction_scale /= UINT64_C(10);
        }
        else if (!saw_digit)
        {
            fraction_value += static_cast<uint64_t>(digit) * UINT64_C(100);
            fraction_scale = UINT64_C(10);
        }
        *index += 1;
        saw_digit = FT_TRUE;
    }
    if (!saw_digit)
        return (FT_FALSE);
    *fraction_milliseconds = fraction_value;
    return (FT_TRUE);
}

ft_bool    time_parse_duration(const char *string_input, t_duration_milliseconds *duration_output)
{
    ft_size_t index;
    ft_bool is_negative;
    ft_bool in_time_section;
    ft_bool saw_component;
    ft_bool saw_weeks;
    ft_bool saw_days;
    ft_bool saw_hours;
    ft_bool saw_minutes;
    ft_bool saw_seconds;
    uint64_t total_magnitude;
    uint64_t component_magnitude;
    uint64_t whole_part;
    uint64_t fraction_part;
    uint64_t component_total;
    t_duration_milliseconds duration_value;
    uint64_t limit_magnitude;
    char designator;
    ft_bool had_fraction;

    if (!string_input || !duration_output)
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    index = 0;
    is_negative = FT_FALSE;
    in_time_section = FT_FALSE;
    saw_component = FT_FALSE;
    saw_weeks = FT_FALSE;
    saw_days = FT_FALSE;
    saw_hours = FT_FALSE;
    saw_minutes = FT_FALSE;
    saw_seconds = FT_FALSE;
    total_magnitude = 0;
    limit_magnitude = static_cast<uint64_t>(std::numeric_limits<int64_t>::max());
    limit_magnitude += UINT64_C(1);
    had_fraction = FT_FALSE;
    if (string_input[index] == '+' || string_input[index] == '-')
    {
        if (string_input[index] == '-')
            is_negative = FT_TRUE;
        index += 1;
    }
    if (string_input[index] != 'P' && string_input[index] != 'p')
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    index += 1;
    if (string_input[index] == '\0')
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    while (string_input[index] != '\0')
    {
        if (string_input[index] == 'T' || string_input[index] == 't')
        {
            if (in_time_section || saw_weeks)
            {
                (void)(FT_ERR_INVALID_ARGUMENT);
                return (FT_FALSE);
            }
            in_time_section = FT_TRUE;
            index += 1;
            if (string_input[index] == '\0')
            {
                (void)(FT_ERR_INVALID_ARGUMENT);
                return (FT_FALSE);
            }
            continue;
        }
        if (!time_parse_duration_read_number(string_input, &index, &whole_part))
        {
            (void)(FT_ERR_INVALID_ARGUMENT);
            return (FT_FALSE);
        }
        fraction_part = 0;
        if (string_input[index] == '.')
        {
            if (!in_time_section)
            {
                (void)(FT_ERR_INVALID_ARGUMENT);
                return (FT_FALSE);
            }
            if (!time_parse_duration_read_fraction(string_input, &index, &fraction_part))
            {
                (void)(FT_ERR_INVALID_ARGUMENT);
                return (FT_FALSE);
            }
            had_fraction = FT_TRUE;
        }
        designator = string_input[index];
        if (designator == '\0')
        {
            (void)(FT_ERR_INVALID_ARGUMENT);
            return (FT_FALSE);
        }
        if (had_fraction && !(designator == 'S' || designator == 's'))
        {
            (void)(FT_ERR_INVALID_ARGUMENT);
            return (FT_FALSE);
        }
        if (designator == 'W' || designator == 'w')
        {
            if (saw_component || in_time_section || saw_days || saw_hours || saw_minutes || saw_seconds)
            {
                (void)(FT_ERR_INVALID_ARGUMENT);
                return (FT_FALSE);
            }
            if (whole_part > limit_magnitude / (UINT64_C(7) * UINT64_C(24) * UINT64_C(60) * UINT64_C(60) * UINT64_C(1000)))
            {
                (void)(FT_ERR_OUT_OF_RANGE);
                return (FT_FALSE);
            }
            component_magnitude = whole_part * (UINT64_C(7) * UINT64_C(24) * UINT64_C(60) * UINT64_C(60) * UINT64_C(1000));
            saw_weeks = FT_TRUE;
        }
        else if (designator == 'D' || designator == 'd')
        {
            if (in_time_section || saw_weeks || saw_days)
            {
                (void)(FT_ERR_INVALID_ARGUMENT);
                return (FT_FALSE);
            }
            if (whole_part > limit_magnitude / (UINT64_C(24) * UINT64_C(60) * UINT64_C(60) * UINT64_C(1000)))
            {
                (void)(FT_ERR_OUT_OF_RANGE);
                return (FT_FALSE);
            }
            component_magnitude = whole_part * (UINT64_C(24) * UINT64_C(60) * UINT64_C(60) * UINT64_C(1000));
            saw_days = FT_TRUE;
        }
        else if (designator == 'H' || designator == 'h')
        {
            if (!in_time_section || saw_weeks || saw_hours)
            {
                (void)(FT_ERR_INVALID_ARGUMENT);
                return (FT_FALSE);
            }
            if (whole_part > limit_magnitude / (UINT64_C(60) * UINT64_C(60) * UINT64_C(1000)))
            {
                (void)(FT_ERR_OUT_OF_RANGE);
                return (FT_FALSE);
            }
            component_magnitude = whole_part * (UINT64_C(60) * UINT64_C(60) * UINT64_C(1000));
            saw_hours = FT_TRUE;
        }
        else if (designator == 'M' || designator == 'm')
        {
            if (!in_time_section)
            {
                (void)(FT_ERR_INVALID_ARGUMENT);
                return (FT_FALSE);
            }
            if (saw_weeks || saw_minutes)
            {
                (void)(FT_ERR_INVALID_ARGUMENT);
                return (FT_FALSE);
            }
            if (whole_part > limit_magnitude / (UINT64_C(60) * UINT64_C(1000)))
            {
                (void)(FT_ERR_OUT_OF_RANGE);
                return (FT_FALSE);
            }
            component_magnitude = whole_part * (UINT64_C(60) * UINT64_C(1000));
            saw_minutes = FT_TRUE;
        }
        else if (designator == 'S' || designator == 's')
        {
            if (!in_time_section || saw_weeks || saw_seconds)
            {
                (void)(FT_ERR_INVALID_ARGUMENT);
                return (FT_FALSE);
            }
            if (whole_part > limit_magnitude / UINT64_C(1000))
            {
                (void)(FT_ERR_OUT_OF_RANGE);
                return (FT_FALSE);
            }
            component_magnitude = whole_part * UINT64_C(1000);
            if (fraction_part > UINT64_C(999))
            {
                (void)(FT_ERR_OUT_OF_RANGE);
                return (FT_FALSE);
            }
            if (component_magnitude > limit_magnitude - fraction_part)
            {
                (void)(FT_ERR_OUT_OF_RANGE);
                return (FT_FALSE);
            }
            component_magnitude += fraction_part;
            saw_seconds = FT_TRUE;
        }
        else
        {
            (void)(FT_ERR_INVALID_ARGUMENT);
            return (FT_FALSE);
        }
        if (!time_parse_duration_add_magnitude(total_magnitude, component_magnitude, &component_total))
        {
            (void)(FT_ERR_OUT_OF_RANGE);
            return (FT_FALSE);
        }
        total_magnitude = component_total;
        saw_component = FT_TRUE;
        index += 1;
    }
    if (!saw_component)
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    if (!is_negative)
    {
        if (total_magnitude > static_cast<uint64_t>(std::numeric_limits<int64_t>::max()))
        {
            (void)(FT_ERR_OUT_OF_RANGE);
            return (FT_FALSE);
        }
        duration_value.milliseconds = static_cast<int64_t>(total_magnitude);
    }
    else
    {
        if (total_magnitude > static_cast<uint64_t>(std::numeric_limits<int64_t>::max()) + UINT64_C(1))
        {
            (void)(FT_ERR_OUT_OF_RANGE);
            return (FT_FALSE);
        }
        if (total_magnitude == static_cast<uint64_t>(std::numeric_limits<int64_t>::max()) + UINT64_C(1))
            duration_value.milliseconds = std::numeric_limits<int64_t>::min();
        else
            duration_value.milliseconds = -static_cast<int64_t>(total_magnitude);
    }
    duration_value.mutex = ft_nullptr;
    duration_value.thread_safe_enabled = FT_FALSE;
    *duration_output = duration_value;
    (void)(FT_ERR_SUCCESS);
    return (FT_TRUE);
}

ft_bool    time_parse_custom(const char *string_input, const char *format, std::tm *time_output, t_time *timestamp_output, ft_bool interpret_as_utc)
{
    std::tm parsed_time;
    std::istringstream input_stream;
    std::time_t epoch_time;

    if (!string_input || !format)
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    ft_memset(&parsed_time, 0, sizeof(parsed_time));
    input_stream.str(string_input);
    input_stream >> std::get_time(&parsed_time, format);
    if (input_stream.fail())
    {
        (void)(FT_ERR_INVALID_ARGUMENT);
        return (FT_FALSE);
    }
    parsed_time.tm_isdst = 0;
    if (interpret_as_utc)
    {
        epoch_time = cmp_timegm(&parsed_time);
        if (epoch_time == static_cast<std::time_t>(-1))
        {
            (void)(FT_ERR_OUT_OF_RANGE);
            return (FT_FALSE);
        }
    }
    else
    {
        epoch_time = std::mktime(&parsed_time);
        if (epoch_time == static_cast<std::time_t>(-1))
        {
            (void)(FT_ERR_OUT_OF_RANGE);
            return (FT_FALSE);
        }
    }
    if (time_output)
    {
        if (interpret_as_utc)
        {
            std::tm utc_time;
            if (cmp_gmtime(&epoch_time, &utc_time) != FT_ERR_SUCCESS)
                return (FT_FALSE);
            *time_output = utc_time;
        }
        else
            *time_output = parsed_time;
    }
    if (timestamp_output)
        *timestamp_output = epoch_time;
    (void)(FT_ERR_SUCCESS);
    return (FT_TRUE);
}

ft_bool    time_parse_custom(const char *string_input, const char *format, std::tm *time_output, t_time *timestamp_output)
{
    return (time_parse_custom(string_input, format, time_output, timestamp_output, FT_FALSE));
}
