JSon_TARGET := JSon.a
JSon_DEBUG_TARGET := JSon_debug.a

JSon_SOURCES :=         formats_json_parsing.cpp \
                formats_json_create_item.cpp \
                formats_json_reader.cpp \
                formats_json_stream_reader.cpp \
                formats_json_stream_writer.cpp \
                formats_json_writer.cpp \
                formats_json_utils.cpp \
                formats_json_document.cpp \
                formats_json_schema.cpp \
                formats_json_schema_evolution.cpp \
                formats_json_dom_bridge.cpp \
                formats_json_serializer.cpp \
                formats_json_thread_safety.cpp

JSon_HEADERS := json.hpp document.hpp json_schema.hpp json_schema_evolution.hpp json_stream_reader.hpp json_stream_writer.hpp json_stream_events.hpp json_dom_bridge.hpp
