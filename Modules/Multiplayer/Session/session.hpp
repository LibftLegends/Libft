#ifndef FT_MULTIPLAYER_SESSION_HPP
# define FT_MULTIPLAYER_SESSION_HPP

#include "../../Engine/Entity/entity_registry.hpp"

class ft_multiplayer_session
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        ft_entity_registry _players;
        uint64_t _ready;
        ft_size_t _capacity;
        ft_bool _playing;

    public:
        ft_multiplayer_session() noexcept;
        ~ft_multiplayer_session() noexcept;
        ft_multiplayer_session(const ft_multiplayer_session &other) = delete;
        ft_multiplayer_session(ft_multiplayer_session &&other) = delete;
        ft_multiplayer_session &operator=(const ft_multiplayer_session &other) = delete;
        ft_multiplayer_session &operator=(ft_multiplayer_session &&other) = delete;

        int32_t initialize(ft_size_t capacity) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_multiplayer_session &other) noexcept;
        ft_size_t size() const noexcept;
        ft_bool playing() const noexcept;
        int32_t join(uint64_t id, ft_entity_handle &player) noexcept;
        int32_t identify(ft_entity_handle player, uint64_t &id) const noexcept;
        int32_t leave(ft_entity_handle player) noexcept;
        int32_t set_ready(ft_entity_handle player, ft_bool ready) noexcept;
        int32_t start(ft_size_t minimum) noexcept;
        int32_t finish() noexcept;
};

#endif
