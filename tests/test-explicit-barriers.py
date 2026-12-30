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

    def test_query_reset_hazards(self):
        header = (COMMAND_C.parent / "vkd3d_private.h").read_text()
        memory = (REPO / "libs" / "vkd3d-common" / "memory.c").read_text()
        types = "".join([
            extract(header, r"^enum vkd3d_query_range_flag\n\{.*?^\};"),
            extract(header, r"^struct vkd3d_query_range\n\{.*?^\};"),
            extract(header, r"^struct vkd3d_query_ranges\n\{.*?^\};"),
        ])
        code = "".join([
            extract(memory, r"^bool vkd3d_array_reserve\(.*?^\}"),
            extract(self.command_text, r"^static bool vkd3d_find_query\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_find_query\(.*?^\}"),
            extract(self.command_text, r"^static void vkd3d_insert_query_range\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_insert_query_range\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_read_query_range\(.*?^\}"),
            extract(self.command_text, r"^bool d3d12_command_list_reset_query\(.*?^\}"),
            extract(self.command_text, r"^static bool vkd3d_query_ranges_overlap\(.*?^\}"),
            extract(self.command_text, r"^static bool vkd3d_merge_query_ranges\(.*?^\}"),
            extract(self.command_text, r"^static bool vkd3d_submission_has_query_reset_hazard\(.*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "query_types.h").write_text(types)
            (out / "functions.h").write_text(code)
            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "barriers" / "query_resets.c"
            subprocess.run([*cc, *flags, "-std=c11", "-Wall", "-Wextra", "-Werror", "-UNDEBUG",
                            "-I", directory, str(source), "-o", str(out / "query_resets")], check=True)
            subprocess.run([str(out / "query_resets")], cwd=out, check=True)

    def test_explicit_barriers(self):
        code = "".join([
            extract(self.command_text, r"^static bool d3d12_command_list_uses_deferred_feature\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_release_omitted_feature_stages\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_uses_dgc_preprocess\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_uses_indirect_compute_patch\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_uses_rt_pipelines\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_uses_rtas\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_uses_stream_output\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_sync_deferred_dgc_preprocess_cmd\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_sync_deferred_indirect_compute_patch_cmd\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_sync_deferred_rt_pipeline\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_sync_deferred_rtas\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_sync_deferred_stream_output\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_sync_deferred_post_execution\(.*?^\}"),
            extract(self.command_text, r"^VkPipelineStageFlags2 vk_queue_shader_stages\(.*?^\}"),
            extract(self.command_text, r"^VkPipelineStageFlags2 vk_command_list_queue_shader_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_command_list_all_uav_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkAccessFlags2 vk_shader_view_dst_access\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_deferred_uav_expand_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkAccessFlags2 vk_filter_deferred_dst_access\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_flush_pending_uav_dst_barrier\(.*?^\}"),
            extract(self.command_text, r"^static VkImageAspectFlags vk_tiler_attachment_writable_aspects\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_resource_tiler_sync_is_trackable\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_pending_tiler_sync_overlaps_resource\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_record_tiler_renderpass_write\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_sync_tiler_renderpass_writes_ex\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_clear_tiler_renderpass_stages\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_emit_tiler_renderpass_sync_barrier\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_flush_tiler_renderpass_writes\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_flush_tiler_renderpass_writes_for_resources\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_subsume_tiler_renderpass_writes\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_subsume_tiler_renderpass_image_write\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_decay_optimal_dsv_resource\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkAccessFlags2 vk_access_flags_strip_reads\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_discard_attachment_barrier\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^enum vkd3d_render_pass_transition_mode\n\{.*?\};"),
            extract(self.command_text, r"^static bool d3d12_resource_requires_shader_visibility_after_transition\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool vk_render_pass_barrier_from_view\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void vk_access_and_stage_flags_from_d3d12_resource_state\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^void d3d12_command_list_consume_clear_uav_global_barrier\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_barrier_batch_init\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_barrier_covered_read_stages\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_clear_active_read_stages_for_barrier\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_barrier_chain_expand_dst_stages\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_barrier_chain_src_covers\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool vk_barrier_chain_dst_access_uav_compatible\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_drain_barrier_chains\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_note_barrier_dst_chain\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 d3d12_command_list_required_barrier_chain_stages\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 d3d12_command_list_barrier_batch_combined_dst\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_barrier_batch_end\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool vk_subresource_range_overlaps\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool vk_image_barrier_overlaps_subresource\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_barrier_batch_add_layout_transition\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_barrier_batch_add_uav_image_transition\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static uint32_t vk_stage_flags_get_pipelines\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool vk_stage_flags_may_chain\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool vk_buffer_range_overlaps\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_barrier_batch_add_buffer_transition\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_barrier_batch_add_global_transition\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_defer_uav_dst_stages\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_subsume_pending_uav_dst_barrier\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 d3d12_command_list_texture_aliasing_dst_stages\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_add_aliasing_barrier\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 d3d12_command_list_barrier_pending_uav_flush_stages\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_has_pending_uav_dst_overlap\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_flush_pending_uav_dst_to_batch\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^enum vkd3d_barrier_src_class\n\{.*?^\};"),
            extract(self.command_text, r"^static bool d3d12_command_list_narrow_compute_burst_barrier\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static D3D12_BARRIER_SYNC d3d12_barrier_expand_sync\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_stage_flags_from_d3d12_barrier\(.*?^\}"),
            extract(self.command_text, r"^static VkAccessFlags2 vk_access_flags_from_d3d12_barrier\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_sanitize_stage_flags_for_access\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_barrier_is_noop\(.*?^\}"),
        ])

        self.run_fixture("explicit_barriers", code)

    def test_initial_transitions(self):
        header = (COMMAND_C.parent / "vkd3d_private.h").read_text()
        memory = (REPO / "libs" / "vkd3d-common" / "memory.c").read_text()
        code = "".join([
            extract(header, r"^enum vkd3d_initial_transition_type\n\{.*?^\};"),
            extract(header, r"^struct vkd3d_initial_transition\n\{.*?^\};"),
            extract(memory, r"^bool vkd3d_array_reserve\(.*?^\}"),
            extract(self.command_text, r"^struct vkd3d_initial_transition_entry\n\{.*?^\};"),
            extract(self.command_text, r"^static uint32_t vkd3d_initial_transition_hash\(.*?^\}"),
            extract(self.command_text, r"^static bool vkd3d_initial_transition_equal\(.*?^\}"),
            extract(self.command_text, r"^static bool vkd3d_initial_transition_compare\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_add_transition\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_track_resource_usage\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_track_query_heap\([^;]*?\n\{.*?^\}"),
        ])
        self.run_fixture("initial_transitions", code)

    def test_barrier_wall(self):
        header = (COMMAND_C.parent / "vkd3d_private.h").read_text()
        shader_main = (REPO / "libs" / "vkd3d-shader" / "vkd3d_shader_main.c").read_text()
        state_c = (REPO / "libs" / "vkd3d" / "state.c").read_text()
        code = "".join([
            extract(shader_main, r"^static bool vkd3d_shader_spirv_is_safe_local_storage_class\(.*?^\}"),
            extract(shader_main, r"^static bool vkd3d_shader_spirv_has_no_uav_writes\(.*?^\}"),
            extract(shader_main, r"^void vkd3d_shader_extract_feature_meta\(.*?^\}"),
            extract(header, r"^static inline bool d3d12_command_list_clear_uav_pending\(.*?^\}"),
            extract(state_c, r"^static VkPipelineStageFlags2 d3d12_pipeline_state_graphics_compute_present_stages\(.*?^\}"),
            extract(state_c, r"^static VkPipelineStageFlags2 d3d12_pipeline_state_graphics_compute_uav_access_stages\(.*?^\}"),
            extract(state_c, r"^static VkPipelineStageFlags2 d3d12_pipeline_state_graphics_compute_srv_access_stages\(.*?^\}"),
            extract(state_c, r"^static VkPipelineStageFlags2 d3d12_pipeline_state_graphics_compute_rtas_trace_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_command_list_all_uav_stages\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_mark_uav_active_all\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_mark_uav_active_stages\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_mark_graphics_draw_active_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 d3d12_pipeline_state_graphics_present_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 d3d12_pipeline_state_graphics_uav_access_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 d3d12_pipeline_state_graphics_srv_access_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 d3d12_pipeline_state_graphics_rtas_trace_stages\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_pipeline_state_graphics_has_vertex_input\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_mark_graphics_pso_active_stages\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_mark_compute_pso_active_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkAccessFlags2 vk_shader_view_dst_access\(.*?^\}"),
            extract(self.command_text, r"^static VkAccessFlags2 vk_access_flags_strip_reads\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^void d3d12_command_list_consume_clear_uav_global_barrier\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_check_render_pass_barrier\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_begin_transfer\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 d3d12_command_list_transfer_flush_stages\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_resolve_transfer_hazards\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_barrier_covered_read_stages\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_clear_active_read_stages_for_barrier\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_barrier_chain_src_covers\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 d3d12_command_list_required_barrier_chain_stages\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^enum vkd3d_barrier_src_class\n\{.*?^\};"),
            extract(self.command_text, r"^static enum vkd3d_barrier_src_class d3d12_resource_state_barrier_src_class\(.*?^\}"),
            extract(self.command_text, r"^static enum vkd3d_barrier_src_class d3d12_barrier_access_src_class\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vk_deferred_uav_expand_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 d3d12_command_list_barrier_pending_uav_flush_stages\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_narrow_compute_burst_barrier\(.*?^\}"),
            extract(self.command_text, r"^void d3d12_command_list_register_clear_uav_pending\(.*?^\}"),
            extract(self.command_text, r"^bool d3d12_command_list_consume_clear_uav_barrier_batch_ex\(.*?^\}"),
            extract(self.command_text, r"^void d3d12_command_list_consume_clear_uav_barrier_batch\([^;]*?\n\{.*?^\}"),
        ])
        self.run_fixture("barrier_wall", code)

    def test_trailing_exec_barrier(self):
        header = (COMMAND_C.parent / "vkd3d_private.h").read_text()
        types = "".join([
            extract(header, r"^enum vkd3d_trailing_barrier_stage\n\{.*?^\};"),
            extract(header, r"^#define VKD3D_TRAILING_BARRIER_ALL\b.*?VKD3D_TRAILING_BARRIER_GRAPHICS\)"),
            extract(header, r"^#define VKD3D_TRAILING_BARRIER_MASK_COUNT\b[^\n]*"),
        ])
        code = "".join([
            extract(self.command_text, r"^static uint8_t vkd3d_queue_supported_trailing_barrier_stages\(.*?^\}"),
            extract(self.command_text, r"^static VkPipelineStageFlags2 vkd3d_trailing_barrier_vk_src_stages\(.*?^\}"),
            extract(self.command_text, r"^static uint8_t vkd3d_trailing_barrier_stages_from_vk\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_mark_trailing_barrier\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_mark_trailing_barrier_for_attachment\([^;]*?\n\{.*?^\}"),
            extract(self.command_text, r"^static VkCommandBuffer d3d12_command_queue_select_trailing_barrier_cb\(.*?^\}"),
        ])
        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "trailing_types.h").write_text(types)
            (out / "functions.h").write_text(code)
            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "barriers" / "trailing_exec_barrier.c"
            subprocess.run([*cc, *flags, "-std=c11", "-Wall", "-Wextra", "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                            "-I", directory, str(source), "-o", str(out / "trailing_exec_barrier")],
                           check=True)
            subprocess.run([str(out / "trailing_exec_barrier")], cwd=out, check=True)

    def run_fixture(self, name, code):
        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "functions.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "barriers" / f"{name}.c"
            subprocess.run([*cc, *flags, "-std=c11", "-Wall", "-Wextra", "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                            "-I", directory, "-I", str(REPO / "include" / "private"), str(source), "-o", str(out / name)],
                           check=True)
            subprocess.run([str(out / name)], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
