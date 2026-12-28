API_TARGET         := API.a
API_DEBUG_TARGET   := API_debug.a

API_SOURCES := network_api_request.cpp network_api_request_tls.cpp network_api_request_async.cpp network_api_promise.cpp network_api_tls_client.cpp \
        network_api_content_length.cpp network_api_connection_pool.cpp network_api_connection_pool_handle.cpp network_api_http_common.cpp network_api_http_plain.cpp \
        network_api_http_tls.cpp network_api_http_retry.cpp network_api_request_error.cpp network_api_transport_hooks.cpp network_api_retry.cpp \
        network_api_request_signing.cpp network_api_request_metrics.cpp network_api_streaming_handler.cpp network_api_retry_policy.cpp

API_HEADERS := api.hpp promise.hpp tls_client.hpp api_internal.hpp api_http_internal.hpp api_http_common.hpp \
        api_request_signing.hpp api_request_metrics.hpp
