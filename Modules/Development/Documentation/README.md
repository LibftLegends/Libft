# Development/Documentation

[documentation.hpp](documentation.hpp) exposes the sorted build feature
index. Enumerate with development_feature_count and development_feature_at,
or pass an exact case-sensitive name to development_feature_find. Returned
strings are immutable and have static lifetime. No initialization or
release is needed. Errors preserve the previous output.

The [consumer](../../../Test/Reference/test_development_documentation.cpp)
checks every entry. Build with `make Development/Documentation` and run
`make test-Development-Documentation`.

From the repository root, search the same manifests with

```sh
python -B tools/build_signature_catalog.py --engine Engine/Entity
python -B tools/build_signature_catalog.py --engine ft_sound_device::open
python -B tools/build_signature_catalog.py --engine Texture --json
python -B tools/build_signature_catalog.py --engine --json
```

JSON includes guide text, public header locations, direct dependencies,
focused test prefixes, build targets and available reference consumers.
The guide is the human-written contract. Check individual headers for
signatures. After changing a feature manifest, regenerate with
`python -B tools/build_signature_catalog.py --write-engine` and verify
with `python -B tools/build_signature_catalog.py --check-engine`.

Search with `python -B tools/build_signature_catalog.py --engine game_buff::get_duration`.
Text searches for a method show matching declarations with their header and owner.
Search for a feature or header to read its guide and all reviewed methods.
This includes interfaces listed in `KIT_HEADERS`, such as the custom sound
backend in Audio/Device.

Add `--json` to return complete matching features, including sibling methods.
For `--engine ft_audio_device::initialize --json`, filter the methods list by
`owner` equal to `ft_audio_device` and `name` equal to `initialize`. This yields
the two adapter overloads. The same feature also contains three initialization
overloads for `ft_sound_device`.

Each JSON result includes a methods list with declarations from public headers, owner and worker rules, error and mutation behavior and test examples. The [reviewed contracts](../../../tools/engine_contracts.json) cover public signatures across the feature manifests, including Game, CardGame and Voxel. Shared voxel declarations are listed under the target that implements them. Run `--check-engine` after changing their reviewed declarations. It checks declared names, feature names and example paths. Run `python -B Test/Reference/test_engine_catalog.py` to check CLI output.
