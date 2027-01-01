Graphics_TARGET := Graphics.a
Graphics_DEBUG_TARGET := Graphics_debug.a
Graphics_FEATURES := Graphics/Renderer Graphics/Render2D Graphics/Animation Graphics/Camera Graphics/Render3D Graphics/Texture Graphics/Material Graphics/Mesh Graphics/Shader Graphics/Lighting Graphics/Shadow Graphics/Particle Graphics/PostProcessing Graphics/RenderTarget Graphics/Camera2D Graphics/Parallax Graphics/Tilemap Graphics/Sprite Graphics/AnimationController Graphics/Culling Graphics/Batching Graphics/Lighting2D Graphics/Animation2D Graphics/Particle2D Graphics/DebugDraw Graphics/Weather

Graphics/Animation_TESTS := test_graphics_animation_
Graphics/Animation_DEPENDS := Graphics/Render2D
Graphics/Animation_SOURCES := graphics_animation.cpp
Graphics/Animation_HEADERS := animation.hpp

Graphics/Camera_TESTS := test_graphics_camera_
Graphics/Camera_DEPENDS := Graphics/Renderer Engine/Transform
Graphics/Camera_SOURCES := graphics_camera.cpp
Graphics/Camera_HEADERS := camera.hpp graphics_camera_internal.hpp

Graphics/Renderer_TESTS := test_graphics_renderer_
Graphics/Renderer_SOURCES := graphics_renderer.cpp
Graphics/Renderer_HEADERS := renderer.hpp graphics_renderer_internal.hpp

Graphics/Render2D_TESTS := test_graphics_render2d_
Graphics/Render2D_DEPENDS := Graphics/Renderer
Graphics/Render2D_SOURCES := graphics_render2d.cpp
Graphics/Render2D_HEADERS := render2d.hpp

Graphics/Render3D_TESTS := test_graphics_render3d_
Graphics/Render3D_DEPENDS := Graphics/Camera
Graphics/Render3D_SOURCES := graphics_render3d.cpp graphics_render3d_projection.cpp
Graphics/Render3D_HEADERS := render3d.hpp projection.hpp

Graphics/Texture_TESTS := test_graphics_texture_
Graphics/Texture_DEPENDS := Graphics/Render2D
Graphics/Texture_SOURCES := graphics_texture.cpp
Graphics/Texture_HEADERS := texture.hpp

Graphics/Material_TESTS := test_graphics_material_
Graphics/Material_DEPENDS := Graphics/Texture
Graphics/Material_SOURCES := graphics_material.cpp
Graphics/Material_HEADERS := material.hpp gpu_material.hpp

Graphics/Mesh_TESTS := test_graphics_mesh_
Graphics/Mesh_DEPENDS := Graphics/Render3D
Graphics/Mesh_SOURCES := graphics_mesh.cpp graphics_mesh_upload.cpp
Graphics/Mesh_HEADERS := mesh.hpp upload.hpp

Graphics/Shader_TESTS := test_graphics_shader_
Graphics/Shader_DEPENDS := Graphics/Material
Graphics/Shader_SOURCES := graphics_shader.cpp
Graphics/Shader_HEADERS := shader.hpp gpu_program.hpp

Graphics/Lighting_TESTS := test_graphics_lighting_
Graphics/Lighting_DEPENDS := Graphics/Camera
Graphics/Lighting_SOURCES := graphics_lighting.cpp graphics_lighting_deferred.cpp
Graphics/Lighting_HEADERS := lighting.hpp deferred.hpp gpu_lighting.hpp

Graphics/Shadow_TESTS := test_graphics_shadow_
Graphics/Shadow_DEPENDS := Graphics/Render3D
Graphics/Shadow_SOURCES := graphics_shadow.cpp graphics_shadow_depth_pass.cpp
Graphics/Shadow_HEADERS := shadow.hpp depth_pass.hpp

Graphics/Particle_TESTS := test_graphics_particle_
Graphics/Particle_DEPENDS := Graphics/Camera
Graphics/Particle_SOURCES := graphics_particle.cpp
Graphics/Particle_HEADERS := particle.hpp

Graphics/PostProcessing_TESTS := test_graphics_post_processing_
Graphics/PostProcessing_DEPENDS := Graphics/Render2D
Graphics/PostProcessing_SOURCES := graphics_post_processing.cpp
Graphics/PostProcessing_HEADERS := post_processing.hpp

Graphics/RenderTarget_TESTS := test_graphics_render_target_
Graphics/RenderTarget_DEPENDS := Graphics/PostProcessing
Graphics/RenderTarget_SOURCES := graphics_render_target.cpp
Graphics/RenderTarget_HEADERS := render_target.hpp

Graphics/Camera2D_TESTS := test_graphics_camera2d_
Graphics/Camera2D_DEPENDS := Graphics/Renderer
Graphics/Camera2D_SOURCES := graphics_camera2d.cpp
Graphics/Camera2D_HEADERS := camera2d.hpp

Graphics/Parallax_TESTS := test_graphics_parallax_
Graphics/Parallax_DEPENDS := Graphics/Render2D
Graphics/Parallax_SOURCES := graphics_parallax.cpp
Graphics/Parallax_HEADERS := parallax.hpp

Graphics/Tilemap_TESTS := test_graphics_tilemap_
Graphics/Tilemap_DEPENDS := Graphics/Render2D
Graphics/Tilemap_SOURCES := graphics_tilemap.cpp
Graphics/Tilemap_HEADERS := tilemap.hpp

Graphics/Sprite_TESTS := test_graphics_sprite_
Graphics/Sprite_DEPENDS := Graphics/Render2D
Graphics/Sprite_SOURCES := graphics_sprite.cpp
Graphics/Sprite_HEADERS := sprite.hpp

Graphics/AnimationController_TESTS := test_graphics_animation_controller_
Graphics/AnimationController_DEPENDS := Graphics/Animation
Graphics/AnimationController_SOURCES := graphics_animation_controller.cpp
Graphics/AnimationController_HEADERS := animation_controller.hpp

Graphics/Culling_TESTS := test_graphics_culling_
Graphics/Culling_DEPENDS := Graphics/Renderer
Graphics/Culling_SOURCES := graphics_culling.cpp
Graphics/Culling_HEADERS := culling.hpp

Graphics/Batching_TESTS := test_graphics_batching_
Graphics/Batching_DEPENDS := Graphics/Culling Graphics/Render2D
Graphics/Batching_SOURCES := graphics_batching.cpp
Graphics/Batching_HEADERS := batching.hpp

Graphics/Lighting2D_TESTS := test_graphics_lighting2d_
Graphics/Lighting2D_DEPENDS := Graphics/Renderer
Graphics/Lighting2D_SOURCES := graphics_lighting2d.cpp
Graphics/Lighting2D_HEADERS := lighting2d.hpp

Graphics/Animation2D_TESTS := test_graphics_animation2d_
Graphics/Animation2D_SOURCES := graphics_animation2d.cpp
Graphics/Animation2D_HEADERS := animation2d.hpp

Graphics/Particle2D_TESTS := test_graphics_particle2d_
Graphics/Particle2D_DEPENDS := Graphics/Renderer
Graphics/Particle2D_SOURCES := graphics_particle2d.cpp
Graphics/Particle2D_HEADERS := particle2d.hpp

Graphics/DebugDraw_TESTS := test_graphics_debug_draw_
Graphics/DebugDraw_DEPENDS := Graphics/Renderer
Graphics/DebugDraw_SOURCES := graphics_debug_draw.cpp
Graphics/DebugDraw_HEADERS := debug_draw.hpp

Graphics/Weather_TESTS := test_graphics_weather_
Graphics/Weather_DEPENDS := Engine/Environment Graphics/Particle2D
Graphics/Weather_SOURCES := graphics_weather.cpp
Graphics/Weather_HEADERS := weather.hpp

Graphics_SOURCES := $(foreach group,$(Graphics_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Graphics_HEADERS := $(foreach group,$(Graphics_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
