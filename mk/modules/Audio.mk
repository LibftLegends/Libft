Audio_TARGET := Audio.a
Audio_DEBUG_TARGET := Audio_debug.a
Audio_FEATURES := Audio/Mixer Audio/Device

Audio/Device_TESTS := test_audio_device_
Audio/Device_DEPENDS := Audio/Mixer
Audio/Device_LIBS := DUMB
Audio/Device_SOURCES := audio_device.cpp
Audio/Device_HEADERS := device.hpp

Audio/Mixer_TESTS := test_audio_mixer_
Audio/Mixer_SOURCES := audio_mixer.cpp
Audio/Mixer_HEADERS := mixer.hpp

Audio_SOURCES := $(foreach group,$(Audio_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Audio_HEADERS := $(foreach group,$(Audio_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
