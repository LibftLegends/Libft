Parser_TARGET := parser.a
Parser_DEBUG_TARGET := parser_debug.a

Parser_SOURCES :=         text_parser_document_backend.cpp \
                text_parser_dom_node.cpp \
                text_parser_dom_document.cpp \
                text_parser_dom_validation_report.cpp \
                text_parser_dom_schema.cpp \
                text_parser_dom_find_path.cpp

Parser_HEADERS := document_backend.hpp dom.hpp
