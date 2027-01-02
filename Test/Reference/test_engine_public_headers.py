"""Verify the engine pilots compile as ordinary C++17 consumers from the repo root."""

import json
import os
from pathlib import Path
import shlex
import subprocess
import sys
import unittest


COMPILER = shlex.split(os.environ.get("CXX", "g++"))
OPTIONS = ["-std=c++17", "-Wall", "-Wextra", "-Werror", "-fsyntax-only"]
PUBLIC = [
    "Modules/Engine/World/world.hpp",
    "Modules/Engine/WorldPartition/world_partition.hpp",
    "Modules/Engine/WorldTime/world_time.hpp",
    "Modules/Engine/Streaming/streaming.hpp",
    "Modules/Engine/EntityStreaming/entity_streaming.hpp",
    "Modules/Engine/Persistence/persistence.hpp",
    "Modules/Engine/ResourceStreaming/resource_streaming.hpp",
    "Modules/Engine/Scheduler/scheduler.hpp",
    "Modules/Audio/Streaming/streaming.hpp",
    "Modules/Graphics/Lighting/deferred.hpp",
    "Modules/Graphics/Shadow/depth_pass.hpp",
    "Modules/Graphics/Camera2D/camera2d.hpp",
    "Modules/Graphics/Parallax/parallax.hpp",
    "Modules/Graphics/Tilemap/tilemap.hpp",
    "Modules/Graphics/Sprite/sprite.hpp",
    "Modules/Graphics/AnimationController/animation_controller.hpp",
    "Modules/Physics/TileCollision/tile_collision.hpp",
    "Modules/Physics/Platformer/platformer.hpp",
    "Modules/Game/Combat2D/combat2d.hpp",
    "Modules/Game/Projectile/projectile.hpp",
    "Modules/Game/Feedback/feedback.hpp",
    "Modules/Development/AssetPipeline/asset_pipeline.hpp",
    "Modules/Game/Level/level.hpp",
    "Modules/Game/Checkpoint/checkpoint.hpp",
    "Modules/Input/Keyboard/keyboard.hpp",
    "Modules/Input/Mouse/mouse.hpp",
    "Modules/Input/Controller/controller.hpp",
    "Modules/Input/Touch/touch.hpp",
    "Modules/Development/Documentation/documentation.hpp",
    "Modules/Development/Validation/validation.hpp",
    "Modules/Development/Capture/capture.hpp",
    "Modules/Development/Profiler/profiler.hpp",
    "Modules/Multiplayer/Matchmaking/matchmaking.hpp",
    "Modules/Multiplayer/Prediction/prediction.hpp",
    "Modules/Multiplayer/Synchronisation/synchronisation.hpp",
    "Modules/Multiplayer/Replication/replication.hpp",
    "Modules/Multiplayer/Session/session.hpp",
    "Modules/Voxel/Streaming/streaming.hpp",
    "Modules/Graphics/RenderTarget/render_target.hpp",
    "Modules/Graphics/Lighting/gpu_lighting.hpp",
    "Modules/Graphics/Material/gpu_material.hpp",
    "Modules/Graphics/Shader/gpu_program.hpp",
    "Modules/Graphics/PostProcessing/post_processing.hpp",
    "Modules/Graphics/Particle/particle.hpp",
    "Modules/Graphics/Shadow/shadow.hpp",
    "Modules/Graphics/Lighting/lighting.hpp",
    "Modules/Graphics/Shader/shader.hpp",
    "Modules/Graphics/Mesh/mesh.hpp",
    "Modules/Graphics/Material/material.hpp",
    "Modules/Graphics/Texture/texture.hpp",
    "Modules/AI/StateMachine/state_machine.hpp",
    "Modules/AI/Decision/decision.hpp",
    "Modules/AI/Perception/perception.hpp",
    "Modules/AI/Steering/steering.hpp",
    "Modules/AI/Navigation/navigation.hpp",
    "Modules/Audio/Device/device.hpp",
    "Modules/Audio/Effects/effects.hpp",
    "Modules/Audio/Mixer/mixer.hpp",
    "Modules/Audio/Music/music.hpp",
    "Modules/Audio/Sound/sound.hpp",
    "Modules/Audio/Spatial/spatial.hpp",
    "Modules/Audio/WavStream/wav_stream.hpp",
    "Modules/Core/Errno/errno_lifecycle.hpp",
    "Modules/Concurrency/PThread/recursive_mutex_helpers.hpp",
    "Modules/Core/CPP_class/class_string.hpp",
    "Modules/Core/Template/map.hpp",
    "Modules/Core/Template/shared_ptr.hpp",
    "Modules/Core/Template/vector.hpp",
    "Modules/Engine/Prefab/prefab.hpp",
    "Modules/Game/Inventory/inventory.hpp",
    "Modules/Graphics/Animation/animation.hpp",
    "Modules/IO/File/file_utils.hpp",
    "Modules/Physics/Constraint/constraint.hpp",
    "Modules/Physics/SpatialPartition/spatial_partition.hpp",
    "Modules/Physics/Trigger/trigger.hpp",
    "Modules/Physics/World/world.hpp",
    "Modules/Physics/Raycast/raycast.hpp",
    "Modules/Physics/RigidBody/rigid_body.hpp",
    "Modules/UI/Accessibility/accessibility.hpp",
    "Modules/UI/Menu/menu.hpp",
    "Modules/UI/Theme/theme.hpp",
    "Modules/UI/Widget/widget.hpp",
]
PRIVATE = [
    "Modules/Audio/Mixer/audio_storage_internal.hpp",
    "Modules/Backends/DUMB/wav_internal.hpp",
    "Modules/Core/Errno/errno_internal.hpp",
    "Modules/Concurrency/PThread/pthread_internal.hpp",
]


def compile_source(*sources, contents=""):
    return subprocess.run(COMPILER + OPTIONS + list(sources), input=contents,
                          capture_output=True, text=True, timeout=180)


class EngineHeaders(unittest.TestCase):
    def test_catalogue_headers_together(self):
        result = subprocess.run(
            [sys.executable, "-B", "tools/build_signature_catalog.py", "--engine", "--json"],
            capture_output=True, check=True, timeout=180,
        )
        features = json.loads(result.stdout)
        headers = sorted({header for feature in features for header in feature["headers"]})
        self.assertIn("Modules/Physics/Platformer/platformer.hpp", headers)
        self.assertIn("Modules/AI/WorldSimulation/world_simulation.hpp", headers)
        for enabled in (False, True):
            with self.subTest(voxel_region_backend=enabled):
                options = ["-DGAME_USE_VOXEL_REGION_BACKEND"] if enabled else []
                source = "".join(f'#include "{header}"\n' for header in headers)
                if enabled:
                    source += "static_assert(sizeof(voxel_runtime_block_handle) > 0);\n"
                source += '#ifdef LIBFT_INTERNAL_HEADERS\n#error "internal flag leaked"\n#endif\n'
                result = compile_source(*options, "-x", "c++", "-", contents=source)
                self.assertEqual(result.returncode, 0, result.stderr)

    def test_self_contained_public_headers(self):
        for header in PUBLIC:
            with self.subTest(header=header):
                result = compile_source("-x", "c++", "-", contents=(
                    f'#include "{header}"\n#include "{header}"\n'
                    '#ifdef LIBFT_INTERNAL_HEADERS\n#error "internal flag leaked"\n#endif\n'
                ))
                self.assertEqual(result.returncode, 0, result.stderr)

    def test_private_headers_still_guarded(self):
        for header in PRIVATE:
            with self.subTest(header=header):
                result = compile_source("-x", "c++", "-", contents=f'#include "{header}"\n')
                self.assertNotEqual(result.returncode, 0)
                self.assertIn("This is a libft internal header", result.stderr)

    def test_public_and_internal_includes_coexist(self):
        for order in [PUBLIC + PRIVATE, PRIVATE + PUBLIC]:
            with self.subTest(first=order[0]):
                source = "".join(f'#include "{path}"\n' for path in order)
                result = compile_source("-DLIBFT_INTERNAL_HEADERS", "-x", "c++", "-", contents=source)
                self.assertEqual(result.returncode, 0, result.stderr)

    def test_vault_consumers(self):
        sources = sorted(str(path) for path in Path("Examples/beacon_vault").glob("*.cpp"))
        self.assertIn(str(Path("Examples/beacon_vault/main.cpp")), sources)
        result = compile_source(*sources, "Examples/graphics_renderer/window/present.cpp",
                                "Test/Reference/test_beacon_vault.cpp",
                                "Test/Reference/test_beacon_vault_view.cpp",
                                "Test/Reference/test_beacon_vault_replay.cpp",
                                "Test/Efficiency/Standalone/check_engine_frames.cpp")
        self.assertEqual(result.returncode, 0, result.stderr)


if __name__ == "__main__":
    unittest.main()
