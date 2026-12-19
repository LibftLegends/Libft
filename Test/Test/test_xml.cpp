#include "../test_internal.hpp"
#include "test_xml_failure_fixture.hpp"
#include "../../Modules/XML/xml.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_xml_parse_simple)
{
    const char *xml = "<root><child>value</child></root>";
    xml_document doc;
    int initialize_result;

    initialize_result = doc.initialize();
    if (initialize_result != FT_ERR_SUCCESS)
        return (0);
    if (doc.load_from_string(xml) != FT_ERR_SUCCESS)
        return (0);
    xml_node *root = doc.get_root();
    if (!root)
        return (0);
    if (root->children.size() != 1)
        return (0);
    xml_node *child = root->children[0];
    int ok = child && child->text && std::strcmp(child->text, "value") == 0;
    char *written = doc.write_to_string();
    if (!written)
        return (0);
    int ok2 = std::strcmp(written, "<root><child>value</child></root>\n") == 0;
    cma_free(written);
    if (ok == 0 || ok2 == 0)
        return (0);
    return (1);
}

#ifdef LIBFT_TEST_BUILD
FT_TEST(test_xml_propagates_child_allocation_failure)
{
    // The parent and first child each take seven allocations.
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root><a/><b/></root>", 15, sizeof(xml_node)));
    return (1);
}
#endif
