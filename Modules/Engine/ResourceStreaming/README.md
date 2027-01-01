# Engine/ResourceStreaming

Use one stationary ft_asset_request per in-flight asset. Call asset_request on the owner and signal a host worker to call asset_work. Only asset_work may run concurrently. Supply nonthrowing ft_resource_provider callbacks that decode on a worker without touching a renderer. Dependencies are null. Return null or a releasable payload even on failure.

asset_collect transfers success into a null pointer. The caller must release it through the provider. Failure releases partial output on the owner. asset_discard cancels unclaimed work or releases completed results. Join workers before final discard and destruction. Never mutate the request in callbacks.

See [resource_streaming.hpp](resource_streaming.hpp) for signatures. Build with `make Engine/ResourceStreaming` and run `make test-Engine-ResourceStreaming`.
