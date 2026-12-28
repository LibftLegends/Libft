Math_TARGET := Math.a
Math_DEBUG_TARGET := Math_debug.a

Math_SOURCES := numerics_math_abs.cpp \
        numerics_math_fabs.cpp \
        numerics_math_fmod.cpp \
        numerics_math_signbit.cpp \
        numerics_math_isnan.cpp \
        numerics_math_isinf.cpp \
        numerics_math_nan.cpp \
        numerics_math_infinity.cpp \
        numerics_math_negative_infinity.cpp \
        numerics_math_indeterminate.cpp \
        numerics_math_swap.cpp \
        numerics_math_clamp.cpp \
        numerics_math_gcd.cpp \
        numerics_math_big_number.cpp \
        numerics_math_lcm.cpp \
        numerics_math_max.cpp \
        numerics_math_min.cpp \
        numerics_math_factorial.cpp \
        numerics_math_absdiff.cpp \
        numerics_math_average.cpp \
        numerics_math_pow.cpp \
        numerics_math_sqrt.cpp \
        numerics_math_exp.cpp \
        numerics_math_log.cpp \
        numerics_math_acos.cpp \
        numerics_math_cos.cpp \
        numerics_math_sin.cpp \
        numerics_math_tan.cpp \
        numerics_math_deg2rad.cpp \
        numerics_math_rad2deg.cpp \
        numerics_math_statistics.cpp \
        numerics_math_roll.cpp \
        numerics_math_eval.cpp \
        numerics_math_roll_utilities.cpp \
        numerics_math_roll_parse_brackets.cpp \
        numerics_math_roll_parse_dice.cpp \
        numerics_math_roll_parse_md.cpp \
        numerics_math_roll_parse_pm.cpp \
        numerics_math_roll_parse_utils.cpp \
        numerics_math_roll_validate_string.cpp \
        numerics_math_roll_validate_utils.cpp \
        numerics_math_validate_int.cpp \
        numerics_math_autodiff.cpp \
        numerics_math_fft.cpp \
        numerics_math_interval.cpp \
        numerics_math_polynomial.cpp \
        numerics_math_linear_algebra.cpp \
        numerics_math_linear_algebra_constructors.cpp \
        numerics_math_linear_algebra_vector2.cpp \
        numerics_math_linear_algebra_vector3.cpp \
        numerics_math_linear_algebra_vector4.cpp \
        numerics_math_linear_algebra_quaternion.cpp

Math_HEADERS := math.hpp roll.hpp math_internal.hpp linear_algebra.hpp vector2.hpp vector3.hpp vector4.hpp matrix2.hpp matrix3.hpp matrix4.hpp quaternion.hpp ft_dual_number.hpp math_fft.hpp math_interval.hpp ft_cubic_spline.hpp
