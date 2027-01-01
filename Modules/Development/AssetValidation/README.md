# Development/AssetValidation

validate_asset_content validates IDs, paths and dependencies before opening assets. Supply a parallel ft_asset_metadata array with nonzero kind, expected format revision and exact size. The ft_probe_asset callback reads metadata through the game's file or archive provider. Failed is the first offending index or SIZE_MAX on success.

See [asset_validation.hpp](asset_validation.hpp) for signatures. Build with `make Development/AssetValidation` and run `make test-Development-AssetValidation`.
