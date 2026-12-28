URI_TARGET := uri.a
URI_DEBUG_TARGET := uri_debug.a

URI_SOURCES := network_uri_internal.cpp \
        network_uri_components_reset.cpp \
        network_uri_components_destroy.cpp \
        network_uri_parse.cpp \
        network_uri_normalize.cpp \
        network_uri_percent_encode_component.cpp \
        network_uri_percent_decode_component.cpp \
        network_uri_query_get_value.cpp \
        network_uri_query_has_key.cpp

URI_HEADERS := uri.hpp uri_internal.hpp
