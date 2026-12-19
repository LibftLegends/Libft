#ifndef TEST_CLI_RESULT_FIXTURE_HPP
# define TEST_CLI_RESULT_FIXTURE_HPP

#include "../test_internal.hpp"
#include "../../Modules/CLI/cli.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

static cli_command single_option_command(cli_option &option, uint8_t type)
{
    cli_command command = {};

    command.name = "tool";
    command.options = &option;
    command.option_count = 1;
    option.long_name = "value";
    option.short_name = 'v';
    option.type = type;
    return (command);
}

#endif
