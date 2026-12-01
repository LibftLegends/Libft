#include "yaml_dom_bridge.hpp"
#include "../Errno/errno.hpp"
#include <memory>
#include <new>

static int32_t yaml_dom_populate_node(const yaml_value *value, ft_dom_node &node) noexcept;

template <typename Name>
static int32_t yaml_dom_append_child(ft_dom_node &parent, const yaml_value *value,
    const Name &name) noexcept
{
    std::unique_ptr<ft_dom_node> child(new (std::nothrow) ft_dom_node());
    if (!child)
        return (FT_ERR_NO_MEMORY);
    int32_t status = child->initialize();
    if (status == FT_ERR_SUCCESS)
        status = child->set_name(name);
    if (status == FT_ERR_SUCCESS)
        status = yaml_dom_populate_node(value, *child);
    if (status == FT_ERR_SUCCESS)
        status = parent.add_child(child.get());
    if (status == FT_ERR_SUCCESS)
        (void)child.release();
    return (status);
}

static int32_t yaml_dom_populate_map(const yaml_value &value, ft_dom_node &node) noexcept
{
    const auto &entries = value.get_map();
    const auto &keys = value.get_map_keys();
    const ft_size_t count = keys.size();
    ft_size_t index = 0;
    const int32_t status = entries.visit_entries(
        [&](const Pair<ft_string, yaml_value *> &entry) noexcept -> int32_t
    {
        if (index >= count || !(entry.key == keys[index]))
            return (FT_ERR_SUCCESS);
        ++index;
        return (yaml_dom_append_child(node, entry.value, entry.key));
    });
    if (status != FT_ERR_SUCCESS)
        return (status);

    // The key list may contain repeated entries or use a different order.
    while (index < count)
    {
        const ft_string &key = keys[index];
        const int32_t child_status = yaml_dom_append_child(node, entries.at(key), key);
        if (child_status != FT_ERR_SUCCESS)
            return (child_status);
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

static int32_t yaml_dom_populate_node(const yaml_value *value, ft_dom_node &node) noexcept
{
    if (!value)
        return (FT_ERR_INVALID_ARGUMENT);
    const yaml_type type = value->get_type();
    if (type == YAML_SCALAR)
    {
        node.set_type(FT_DOM_NODE_VALUE);
        return (node.set_value(value->get_scalar()));
    }
    if (type == YAML_MAP)
    {
        node.set_type(FT_DOM_NODE_OBJECT);
        return (yaml_dom_populate_map(*value, node));
    }
    if (type == YAML_LIST)
    {
        node.set_type(FT_DOM_NODE_ARRAY);
        const auto &list = value->get_list();
        const ft_size_t count = list.size();
        ft_size_t index = 0;
        while (index < count)
        {
            const int32_t status = yaml_dom_append_child(node, list[index], "item");
            if (status != FT_ERR_SUCCESS)
                return (status);
            ++index;
        }
        return (FT_ERR_SUCCESS);
    }
    return (FT_ERR_INVALID_ARGUMENT);
}

int32_t yaml_value_to_dom(const yaml_value *value, ft_dom_document &dom) noexcept
{
    if (!value)
        return (FT_ERR_INVALID_ARGUMENT);
    std::unique_ptr<ft_dom_node> root(new (std::nothrow) ft_dom_node());
    if (!root)
        return (FT_ERR_NO_MEMORY);
    int32_t status = root->initialize();
    if (status == FT_ERR_SUCCESS)
        status = root->set_name("yaml");
    if (status == FT_ERR_SUCCESS)
        status = yaml_dom_populate_node(value, *root);
    if (status == FT_ERR_SUCCESS)
        status = dom.replace_root(root.get());
    if (status == FT_ERR_SUCCESS)
        (void)root.release();
    return (status);
}

static yaml_value *yaml_dom_build_value(const ft_dom_node *node) noexcept
{
    if (!node)
        return (ft_nullptr);
    const ft_dom_node_type type = node->get_type();
    if (type != FT_DOM_NODE_VALUE && type != FT_DOM_NODE_ARRAY && type != FT_DOM_NODE_OBJECT)
        return (ft_nullptr);

    std::unique_ptr<yaml_value> result(new (std::nothrow) yaml_value());
    if (!result || result->initialize() != FT_ERR_SUCCESS)
        return (ft_nullptr);
    if (type == FT_DOM_NODE_VALUE)
    {
        const ft_string &scalar = node->get_value();
        if (result->assign_scalar(scalar.c_str(), scalar.size()) != FT_ERR_SUCCESS)
            return (ft_nullptr);
        return (result.release());
    }

    yaml_type container_type = YAML_LIST;
    if (type == FT_DOM_NODE_OBJECT)
        container_type = YAML_MAP;
    result->set_type(container_type);
    const auto &children = node->get_children();
    const ft_size_t count = children.size();
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_dom_node *child_node = children[index];
        std::unique_ptr<yaml_value> child(yaml_dom_build_value(child_node));
        if (!child)
            return (ft_nullptr);
        int32_t status;
        if (type == FT_DOM_NODE_ARRAY)
            status = result->try_add_list_item(child.get());
        else
            status = result->try_add_map_item(child_node->get_name(), child.get());
        if (status != FT_ERR_SUCCESS)
            return (ft_nullptr);
        (void)child.release();
        ++index;
    }
    return (result.release());
}

yaml_value *yaml_value_from_dom(const ft_dom_document &dom) noexcept
{
    ft_bool lock_acquired = FT_FALSE;
    if (dom.lock(&lock_acquired) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    yaml_value *result = yaml_dom_build_value(dom.get_root());
    dom.unlock(lock_acquired);
    return (result);
}
