"""Exercise explicit barrier narrowing, buffer barrier batching, and lazy feature stage gating without a game or GPU.

Complete function definitions are extracted directly from libs/vkd3d/command.c.
A missing or ambiguous definition fails the test.
"""

import os
from pathlib import Path
import re
import shlex
import subprocess
import tempfile
import unittest

TESTS = Path(__file__).resolve().parent
REPO = TESTS.parent
COMMAND_C = REPO / "libs" / "vkd3d" / "command.c"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class ExplicitBarriers(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.command_text = COMMAND_C.read_text()

    def test_explicit_barriers(self):
        code = "".join([
            extract(self.command_text, r"^static void d3d12_command_list_mark_omitted_feature_stage\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_release_omitted_feature_stages\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_uses_dgc_preprocess\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_uses_rt_pipelines\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_uses_rtas\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_uses_stream_output\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_sync_deferred_dgc_preprocess_cmd\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_sync_deferred_rt_pipeline\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_sync_deferred_rtas\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_sync_deferred_stream_output\(.*?^\}"),
            extract(self.command_text, r"^VkPipelineStageFlags2 vk_queue_shader_stages\(.*?^\}"),
            extract(self.command_text, r"^VkPipelineStageFlags2 vk_command_list_queue_shader_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_command_list_all_uav_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkAccessFlags2 vk_shader_view_dst_access\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_flush_pending_uav_dst_barrier\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_sync_tiler_renderpass_writes\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_decay_optimal_dsv_resource\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkAccessFlags2 vk_access_flags_strip_reads\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_discard_attachment_barrier\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^enum vkd3d_render_pass_transition_mode\n\{.*?\};"),
            extract(self.command_text, r"^static bool d3d12_resource_requires_shader_visibility_after_transition\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool vk_render_pass_barrier_from_view\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void vk_access_and_stage_flags_from_d3d12_resource_state\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_barrier_batch_init\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_barrier_batch_end\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool vk_subresource_range_overlaps\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool vk_image_barrier_overlaps_subresource\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_barrier_batch_add_layout_transition\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static uint32_t vk_stage_flags_get_pipelines\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool vk_stage_flags_may_chain\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool vk_buffer_range_overlaps\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_barrier_batch_add_buffer_transition\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_barrier_batch_add_global_transition\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static D3D12_BARRIER_SYNC d3d12_barrier_expand_sync\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_stage_flags_from_d3d12_barrier\(.*?^\}"),
            extract(self.command_text, r"^static VkAccessFlags2 vk_access_flags_from_d3d12_barrier\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_sanitize_stage_flags_for_access\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_barrier_is_noop\(.*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "functions.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "barriers" / "explicit_barriers.c"
            subprocess.run([*cc, *flags, "-std=c11", "-Wall", "-Wextra", "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                            "-I", directory, str(source), "-o", str(out / "explicit_barriers")],
                           check=True)
            subprocess.run([str(out / "explicit_barriers")], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
