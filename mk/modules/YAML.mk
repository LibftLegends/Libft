YAML_TARGET := YAML.a
YAML_DEBUG_TARGET := YAML_debug.a

YAML_SOURCES := formats_yaml_reader.cpp \
        formats_yaml_value.cpp \
        formats_yaml_reader_utils.cpp \
        formats_yaml_writer.cpp \
        formats_yaml_dom_bridge.cpp \
        formats_yaml_serializer.cpp

YAML_HEADERS := yaml.hpp yaml_dom_bridge.hpp
