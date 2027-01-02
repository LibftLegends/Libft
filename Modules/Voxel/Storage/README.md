# Voxel/Storage

Save generation settings as binary data or JSON. Load saved binary
settings with `voxel_generation_config_load_file` or
`voxel_generation_config_deserialize`. For actual chunk contents, use
[Game/Terrain](../../Game/Terrain/README.md).

| From the Libft root | Command or location |
| --- | --- |
| Headers | [Binary API](../Generation/api.hpp), [JSON methods](../Block/config.hpp) |
| Direct gameplay dependencies | [Voxel/Generation](../../Voxel/Generation/README.md) |
| Build | `make Voxel/Storage` |
| Default archive | `build/features/Voxel/Storage.a` |
| Focused tests | `make test-Voxel-Storage` |

See the [Voxel overview](../README.md) and [lifecycle rules](../../../AGENTS.md).

## Choosing a format

- Binary serialization clears the destination byte buffer after validation.
  Use a fresh buffer if earlier data must survive a failed write. Decoding
  starts at offset zero. Register runtime blocks by their saved names before
  loading a configuration.
- For JSON, call `serialize_json` on an initialized configuration or one of
  its component records. Failure preserves the previous output string.
  `VOXEL_JSON_FILE_CREATE_ONLY` protects an existing file.
  `VOXEL_JSON_FILE_REPLACE` truncates first, so an I/O failure can leave
  partial data.

See the [binary failure tests](../../../Test/Test/test_voxel_binary_failures.cpp)
and [JSON failure tests](../../../Test/Test/test_voxel_json_failure_sweep.cpp).
