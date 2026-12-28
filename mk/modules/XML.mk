XML_TARGET         := XMLParser.a
XML_DEBUG_TARGET   := XMLParser_debug.a

XML_SOURCES := formats_xml_document.cpp \
        formats_xml_node_thread_safety.cpp \
        formats_xml_dom_bridge.cpp \
        formats_xml_serializer.cpp

XML_HEADERS := xml.hpp xml_document.hpp xml_dom_bridge.hpp
