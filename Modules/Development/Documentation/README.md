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
python -B tools/build_signature_catalog.py --engine Texture --json
python -B tools/build_signature_catalog.py --engine --json
```

JSON includes guide text, public header locations, direct dependencies,
focused test prefixes, build targets and available reference consumers.
The guide is the human-written contract. Check individual headers for
signatures. After changing a feature manifest, regenerate with
`python -B tools/build_signature_catalog.py --write-engine` and verify
with `python -B tools/build_signature_catalog.py --check-engine`.
