Multiplayer_TARGET := Multiplayer.a
Multiplayer_DEBUG_TARGET := Multiplayer_debug.a
Multiplayer_FEATURES := Multiplayer/Session Multiplayer/Replication Multiplayer/Synchronisation

Multiplayer/Session_TESTS := test_multiplayer_session_
Multiplayer/Session_DEPENDS := Engine/Entity
Multiplayer/Session_SOURCES := multiplayer_session.cpp
Multiplayer/Session_HEADERS := session.hpp

Multiplayer/Replication_TESTS := test_multiplayer_replication_
Multiplayer/Replication_SOURCES := multiplayer_replication.cpp
Multiplayer/Replication_HEADERS := replication.hpp

Multiplayer/Synchronisation_TESTS := test_multiplayer_synchronisation_
Multiplayer/Synchronisation_SOURCES := multiplayer_synchronisation.cpp
Multiplayer/Synchronisation_HEADERS := synchronisation.hpp

Multiplayer_SOURCES := $(foreach group,$(Multiplayer_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Multiplayer_HEADERS := $(foreach group,$(Multiplayer_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
