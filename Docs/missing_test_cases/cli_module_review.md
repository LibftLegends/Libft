# CLI module review

[CLI completion draft registrations](cli_completion_drafts.md) are awaiting compilation and execution. The original audit follows.

The [source manifest](../../mk/modules/CLI.mk) defines the built methods. The [public API](../../Modules/CLI/cli.hpp) exposes caller-owned command and option tables, which the config parser can populate with module-owned strings. The [first-intake ledger](cli.md) records the 32 registered CLI bodies and the original 51 missing cases. The root test graph discovers those files through its wildcard.

| Area | Checklist | New cases | Ownership |
|---|---|---:|---:|
| Argument parsing and defaults | [Parser follow-up](cli_parse_followup.md) | 32 | 2 |
| Config text, files and storage | [Config follow-up](cli_config_followup.md) | 33 | 8 |
| Lookup and numeric conversion | [Numeric and lookup follow-up](cli_lookup_and_numeric_followup.md) | 13 | 0 |
| Validation and help | [Validation and help follow-up](cli_validate_help_followup.md) | 18 | 0 |
| Completion generation | [Completion follow-up](cli_completion_followup.md) | 12 | 0 |
| **Added** | One independently registered test per accepted row | **108** | **10** |

The current count is **159 missing cases**, including 10 ownership cases. Three completion buffer sizes and the getter guard outcomes were already in the original ledger. Treat later detailed specifications for those behaviors as refinements without a second count.

- The parser clears published results and owned config storage before verifying a new argument sequence. The follow-up specifies transactional error behavior for ordinary late failures and preservation of the prior selection and option data. [Parse follow-up](cli_parse_followup.md)
- Whitespace skipping can cross the config line boundary after an explicitly empty value. The config tests distinguish empty text, empty string values, comments, nested paths and failed file operations. A separate public cleanup contract covers module-owned strings throughout the caller's tree. [Config follow-up](cli_config_followup.md)
- The double conversion can publish a partially converted value before rejecting trailing characters, and the conversion does not check the finite result range. The documented fixtures distinguish valid finite values and representable subnormals from overflow, underflow to zero and nonfinite input. [Numeric follow-up](cli_lookup_and_numeric_followup.md)
- The completion generator can mistake the separate value of a valid option for a subcommand. New ordinary completion cases cover long, short and inline forms, along with exact text and buffer limits. [Completion follow-up](cli_completion_followup.md)

The bare double-dash grammar, additional signed spellings for unsigned options, and any change to the scope of long-name lookups remain explicit API decisions. Changes to implementation, test registrations and native Windows verification are pending.
