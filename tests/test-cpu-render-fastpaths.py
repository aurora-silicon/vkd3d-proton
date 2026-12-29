"""Exercise CPU Render thread fast paths without a GPU.

Complete function definitions are extracted directly from include/private/copy_utils.h,
libs/vkd3d/resource.c, libs/vkd3d/device.c, libs/vkd3d/va_map.c, and libs/vkd3d/command.c.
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
PRIVATE_HEADER = REPO / "libs" / "vkd3d" / "vkd3d_private.h"
RESOURCE_C = REPO / "libs" / "vkd3d" / "resource.c"
DEVICE_C = REPO / "libs" / "vkd3d" / "device.c"
VA_MAP_C = REPO / "libs" / "vkd3d" / "va_map.c"
COMMAND_C = REPO / "libs" / "vkd3d" / "command.c"
COPY_UTILS_H = REPO / "include" / "private" / "copy_utils.h"
SPINLOCK_H = REPO / "include" / "private" / "vkd3d_spinlock.h"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class CpuRenderFastpaths(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.header_text = PRIVATE_HEADER.read_text()
        cls.resource_text = RESOURCE_C.read_text()
        cls.device_text = DEVICE_C.read_text()
        cls.va_map_text = VA_MAP_C.read_text()
        cls.command_text = COMMAND_C.read_text()
        cls.copy_utils_text = COPY_UTILS_H.read_text()
        cls.spinlock_text = SPINLOCK_H.read_text()

    def test_arm64ec_simd_and_yield_guards_present(self):
        self.assertIn("defined(__arm64ec__)", self.copy_utils_text)
        self.assertIn("stnp %q0, %q1", self.copy_utils_text)
        self.assertIn("dmb oshst", self.copy_utils_text)
        self.assertIn("vkd3d_memcpy_aligned_128_cached", self.copy_utils_text)
        self.assertIn("defined(__arm64ec__)", self.spinlock_text)
        self.assertIn("yield", self.spinlock_text)

    def test_cached_null_payload_used_in_all_split_sites(self):
        for fn_pat in [
            r"^void d3d12_desc_create_cbv\(.*?^\}",
            r"^static void vkd3d_create_buffer_srv\(.*?^\}",
            r"^static void vkd3d_create_texture_srv\(.*?^\}",
            r"^static void vkd3d_create_buffer_uav\([^;]*?^\{.*?^\}",
            r"^static void vkd3d_create_texture_uav\(.*?^\}",
        ]:
            fn = extract(self.resource_text, fn_pat)
            self.assertIn("d3d12_desc_write_cached_null_payload(", fn)

    def test_command_hotpath_fast_exits_present(self):
        upd_desc = extract(self.command_text, r"^static void d3d12_command_list_update_descriptors\(.*?^\}")
        self.assertIn("bindings->legacy_descriptor_set_dirty_mask", upd_desc)
        self.assertIn("global_heap_dirty", upd_desc)

        end_xfer = extract(self.command_text, r"^static inline void d3d12_command_list_end_transfer_batch\([^;]*?^\{.*?^\}")
        self.assertIn("VKD3D_BATCH_TYPE_NONE", end_xfer)
        self.assertIn("read_after_write_hazard_stages", end_xfer)
        self.assertIn("shader_resource_execution_stages_are_idle", end_xfer)

        rtas_flush = extract(self.command_text, r"^static void d3d12_command_list_flush_rtas_batch\([^;]*?^\{.*?^\}")
        self.assertIn("rtas_batch->build_info_count | rtas_batch->postbuild_infos_count", rtas_flush)

        upd_dyn = extract(self.command_text, r"^static void d3d12_command_list_update_dynamic_state\(.*?^\}")
        self.assertIn("VK_STENCIL_FACE_FRONT_AND_BACK", upd_dyn)

        set_heaps = extract(self.command_text, r"^static void STDMETHODCALLTYPE d3d12_command_list_SetDescriptorHeaps\(.*?^\}")
        self.assertIn("!list->dgc_batch.draws_count", set_heaps)
        self.assertIn("new_res == list->descriptor_heap.buffers.resource.heap", set_heaps)

    def test_cpu_render_fastpaths_runtime(self):
        extracted = "".join([
            extract(self.resource_text, r"^static inline void d3d12_desc_copy_aligned_bytes\(.*?^\}"),
            extract(self.resource_text, r"^static inline void d3d12_desc_write_cached_null_payload\(.*?^\}"),
            extract(self.resource_text, r"^static inline size_t d3d12_desc_split_128_raw_stride\(.*?^\}"),
            extract(self.resource_text, r"^static inline size_t d3d12_desc_sampler_buffer_stride\(.*?^\}"),
            extract(self.resource_text, r"^static void d3d12_desc_gather_split_128\(.*?^\}"),
            extract(self.resource_text, r"^static void d3d12_desc_gather_sampler_buffer\(.*?^\}"),
            extract(self.resource_text, r"^bool d3d12_desc_copy_descriptors_split_128\(.*?^\}"),
            extract(self.va_map_text, r"^static inline struct vkd3d_unique_resource \*vkd3d_va_map_deref_mutable\(.*?^\}"),
            extract(self.command_text, r"^static inline void vkd3d_pipeline_bindings_reset\(.*?^\}"),
            extract(self.command_text, r"^static unsigned int d3d12_command_list_fetch_root_descriptor_vas\(.*?^\}"),
            extract(self.command_text, r"^static UINT64 STDMETHODCALLTYPE d3d12_fence_GetCompletedValue\(.*?^\}"),
            extract(self.command_text, r"^void d3d12_command_queue_add_submission_locked\(.*?^\}"),
            extract(self.device_text, r"^HRESULT d3d12_device_get_scratch_buffer\(.*?^\}"),
            extract(self.device_text, r"^void d3d12_device_return_scratch_buffer\(.*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "extracted_fastpaths.h").write_text(extracted)

            cc = shlex.split(os.environ.get("CC", "cc"))
            source = TESTS / "state" / "cpu_render_fastpaths.c"

            # 1. Build and run with -O2 and strict warnings.
            exe_o2 = out / "cpu_render_fastpaths_o2"
            subprocess.run([
                *cc, "-O2", "-std=c11", "-pthread",
                "-Wall", "-Wextra", "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                "-I", directory,
                "-I", str(REPO / "include" / "private"),
                str(source), "-o", str(exe_o2),
            ], check=True)
            subprocess.run([str(exe_o2)], cwd=out, check=True)

            # 2. Build and run with ASan + UBSan if supported by host compiler.
            exe_san = out / "cpu_render_fastpaths_san"
            san_cmd = [
                *cc, "-O1", "-g", "-std=c11", "-pthread",
                "-fsanitize=address,undefined", "-fno-omit-frame-pointer",
                "-Wall", "-Wextra", "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                "-I", directory,
                "-I", str(REPO / "include" / "private"),
                str(source), "-o", str(exe_san),
            ]
            res = subprocess.run(san_cmd, capture_output=True, text=True)
            if res.returncode == 0:
                subprocess.run([str(exe_san)], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
