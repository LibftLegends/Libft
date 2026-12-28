Geometry_TARGET := geometry.a
Geometry_DEBUG_TARGET := geometry_debug.a

Geometry_SOURCES := numerics_geometry_aabb.cpp \
        numerics_geometry_3d.cpp \
        numerics_geometry_collision.cpp \
        numerics_geometry_circle.cpp \
        numerics_geometry_lock_tracker.cpp \
        numerics_geometry_sphere.cpp

Geometry_HEADERS := geometry.hpp aabb.hpp circle.hpp geometry_3d.hpp geometry_lock_tracker.hpp sphere.hpp
