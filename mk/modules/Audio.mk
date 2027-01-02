Audio_TARGET := Audio.a
Audio_DEBUG_TARGET := Audio_debug.a
Audio_FEATURES := Audio/Mixer Audio/Device Audio/Sound Audio/Spatial Audio/Effects Audio/Music Audio/WavStream Audio/Occlusion Audio/Ambience Audio/AdaptiveMusic Audio/Streaming Audio/Surface

Audio/WavStream_TESTS := test_audio_wav_stream_
Audio/WavStream_DEPENDS := Audio/Music
Audio/WavStream_LIBS := DUMB
Audio/WavStream_SOURCES := audio_wav_stream.cpp
Audio/WavStream_HEADERS := wav_stream.hpp

Audio/Music_TESTS := test_audio_music_
Audio/Music_DEPENDS := Audio/Mixer
Audio/Music_SOURCES := audio_music.cpp
Audio/Music_HEADERS := music.hpp

Audio/Effects_TESTS := test_audio_effects_
Audio/Effects_DEPENDS := Audio/Mixer
Audio/Effects_SOURCES := audio_delay.cpp
Audio/Effects_HEADERS := effects.hpp

Audio/Spatial_TESTS := test_audio_spatial_
Audio/Spatial_DEPENDS := Audio/Mixer
Audio/Spatial_SOURCES := audio_spatial.cpp
Audio/Spatial_HEADERS := spatial.hpp

Audio/Sound_TESTS := test_audio_sound_
Audio/Sound_DEPENDS := Audio/Mixer
Audio/Sound_LIBS := DUMB
Audio/Sound_SOURCES := audio_sound.cpp
Audio/Sound_HEADERS := sound.hpp

Audio/Device_TESTS := test_audio_device_
Audio/Device_DEPENDS := Audio/Mixer
Audio/Device_LIBS := DUMB
Audio/Device_SOURCES := audio_device.cpp
Audio/Device_HEADERS := device.hpp
Audio/Device_KIT_HEADERS := Modules/Backends/DUMB/sound_device.hpp

Audio/Mixer_TESTS := test_audio_mixer_
Audio/Mixer_SOURCES := audio_mixer.cpp
Audio/Mixer_HEADERS := mixer.hpp audio_storage_internal.hpp

Audio/Occlusion_TESTS := test_audio_occlusion_
Audio/Occlusion_SOURCES := audio_occlusion.cpp
Audio/Occlusion_HEADERS := occlusion.hpp

Audio/Ambience_TESTS := test_audio_ambience_
Audio/Ambience_SOURCES := audio_ambience.cpp
Audio/Ambience_HEADERS := ambience.hpp

Audio/AdaptiveMusic_TESTS := test_audio_adaptive_music_
Audio/AdaptiveMusic_SOURCES := audio_adaptive_music.cpp
Audio/AdaptiveMusic_HEADERS := adaptive_music.hpp

Audio/Streaming_TESTS := test_audio_streaming_
Audio/Streaming_DEPENDS := Audio/Music
Audio/Streaming_SOURCES := audio_streaming.cpp
Audio/Streaming_HEADERS := streaming.hpp

Audio/Surface_TESTS := test_audio_surface_
Audio/Surface_SOURCES := audio_surface.cpp
Audio/Surface_HEADERS := surface.hpp

Audio_SOURCES := $(foreach group,$(Audio_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Audio_HEADERS := $(foreach group,$(Audio_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
