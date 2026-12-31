# Development/Validation

[development_validate_assets](validation.hpp) checks a small version 1 asset
manifest before loading. Each entry has a unique nonzero ID, a unique
case-sensitive relative path and one optional dependency ID. Zero means
no dependency. Forward references work. Missing dependencies and cycles
fail before invoking any callback.

Use slash-separated null-terminated paths without empty components, dot
components, backslashes or colons. Path checks are lexical. Supply a host
check callback for actual file access, exact case on disk, formats and
game-specific schema checks. It runs in manifest order and its first error
is returned unchanged. Pass nullptr for structural checks alone.

The failed index identifies the first invalid record, the start of the
first broken dependency chain or the first rejected callback. SIZE_MAX
means success or a bad array argument. The host retains all storage.
Run `make Development/Validation` and `make test-Development-Validation`.
