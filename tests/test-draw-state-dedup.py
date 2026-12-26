"""Exercise draw-recording state deduplication and hoisted CBV tracking without a GPU.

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
STATE_C = REPO / "libs" / "vkd3d" / "state.c"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class DrawStateDedup(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.command_text = COMMAND_C.read_text()
        cls.state_text = STATE_C.read_text()

    def test_hoist_table_mask_populated_in_state_c(self):
        self.assertIn("root_signature->hoist_info.table_mask |= 1ull << i;", self.state_text)

    def test_draw_state_dedup_and_hoisted_cbv(self):
        code = "".join([
            extract(self.command_text, r"^static void d3d12_command_list_invalidate_push_constants\(.*?^\}"),
            extract(self.command_text, r"^void d3d12_command_list_invalidate_root_parameters\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_fetch_descriptor_table_offsets\(.*?^\}"),
            extract(self.command_text, r"^static unsigned int d3d12_command_list_fetch_root_descriptor_vas\(.*?^\}"),
            extract(self.command_text, r"^void d3d12_command_list_fetch_root_parameter_data\(.*?^\}"),
            extract(self.command_text, r"^static inline unsigned int d3d12_last_root_parameter\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_update_push_constants\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_update_hoisted_descriptors\(.*?^\}"),
            extract(self.command_text, r"^static void STDMETHODCALLTYPE d3d12_command_list_RSSetViewports\(.*?^\}"),
            extract(self.command_text, r"^static void STDMETHODCALLTYPE d3d12_command_list_RSSetScissorRects\(.*?^\}"),
            extract(self.command_text, r"^static void vkd3d_pipeline_bindings_set_dirty_sets\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_set_descriptor_heaps\(.*?^\}"),
            extract(self.command_text, r"^static inline void d3d12_command_list_set_descriptor_table_offset\(.*?^\}"),
            extract(self.command_text, r"^static inline void d3d12_command_list_set_descriptor_table_embedded\(.*?^\}"),
            extract(self.command_text, r"^static inline void d3d12_command_list_set_descriptor_table\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_set_root_constants\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_set_push_descriptor_info\(.*?^\}"),
            extract(self.command_text, r"^static bool d3d12_command_list_set_root_descriptor_va\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_set_root_descriptor\(.*?^\}"),
            extract(self.command_text, r"^static void STDMETHODCALLTYPE d3d12_command_list_IASetIndexBuffer\(.*?^\}"),
            extract(self.command_text, r"^static void STDMETHODCALLTYPE d3d12_command_list_IASetVertexBuffers\(.*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "functions.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "state" / "draw_state_dedup.c"
            subprocess.run([*cc, *flags, "-std=c11", "-Wall", "-Wextra", "-Wno-unused-parameter",
                            "-Werror", "-UNDEBUG", "-I", directory, str(source),
                            "-o", str(out / "draw_state_dedup")],
                           check=True)
            subprocess.run([str(out / "draw_state_dedup")], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
