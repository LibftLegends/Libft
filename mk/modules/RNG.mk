RNG_TARGET := RNG.a
RNG_DEBUG_TARGET := RNG_debug.a

RNG_SOURCES := numerics_RNG_dice_roll.cpp numerics_RNG_engine.cpp numerics_RNG_random_int.cpp numerics_RNG_random_float.cpp \
       numerics_RNG_random_vector.cpp \
       numerics_RNG_random_normal.cpp numerics_RNG_random_exponential.cpp numerics_RNG_random_poisson.cpp \
       numerics_RNG_random_binomial.cpp numerics_RNG_random_geometric.cpp numerics_RNG_random_gamma.cpp \
       numerics_RNG_random_beta.cpp numerics_RNG_random_chi_squared.cpp numerics_RNG_distribution_functions.cpp \
       numerics_RNG_random_seed.cpp numerics_RNG_secure_bytes.cpp numerics_RNG_secure_wrappers.cpp \
       numerics_RNG_seed_value.cpp \
       numerics_RNG_stream.cpp \
       numerics_RNG_stream_split.cpp numerics_RNG_uuid.cpp

RNG_HEADERS := rng.hpp rng_internal.hpp deck.hpp loot_table.hpp rng_stream.hpp
