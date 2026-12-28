"""Exercise the Cyberpunk shadow/reflection overlap functions without a game or GPU.

Only complete definitions are extracted directly from libs/vkd3d/vkd3d_private.h
and libs/vkd3d/command.c. The C fixtures supply the external types and Vulkan
calls. A missing or ambiguous definition fails the test.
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
DESCRIPTOR_DEBUG_HEADER = REPO / "libs" / "vkd3d" / "vkd3d_descriptor_debug.h"
COMMAND_C = REPO / "libs" / "vkd3d" / "command.c"
DEVICE_C = REPO / "libs" / "vkd3d" / "device.c"
WORKAROUNDS_C = REPO / "libs" / "vkd3d" / "device_workarounds.c"
RESOURCE_C = REPO / "libs" / "vkd3d" / "resource.c"
STATE_C = REPO / "libs" / "vkd3d" / "state.c"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class CyberpunkOverlap(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.header_text = PRIVATE_HEADER.read_text()
        cls.descriptor_debug_text = DESCRIPTOR_DEBUG_HEADER.read_text()
        cls.command_text = COMMAND_C.read_text()
        cls.device_text = DEVICE_C.read_text()
        cls.workarounds_text = WORKAROUNDS_C.read_text()
        cls.state_text = STATE_C.read_text()

    def build_and_run(self, name, records, code):
        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "records.h").write_text(records)
            (out / "functions.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "cyberpunk" / f"{name}.c"
            subprocess.run([*cc, *flags, "-std=c11", "-UNDEBUG", "-I", directory,
                            str(source), "-o", str(out / name)], check=True)
            subprocess.run([str(out / name)], cwd=out, check=True)

    def run_fixture(self, name, functions):
        if name == "reflection":
            records = extract(self.header_text, r"^struct cp_reflection_record\n\{.*?^\};")
        else:
            records = extract(self.header_text, r"^#define CP_VIEW_ROWS .*?^struct cp_view_record\n\{.*?^\};")
        code = "".join(extract(self.command_text, rf"^static [^\n(]+\b{fn}\(.*?^\}}")
                       for fn in functions.split())
        self.build_and_run(name, records, code)

    def test_recording(self):
        self.run_fixture("recording", """
            cp_view_vs cp_view_transition cp_view_before_barrier cp_reflection_range
            cp_view_mixed_release cp_view_copy cp_view_depth_only cp_view_next
        """)

    def test_publication(self):
        self.run_fixture("publication", """
            cp_view_cbv_table cp_view_private_slot cp_view_table
            cp_reflection_range cp_view_alias cp_view_publish
        """)

    def test_reflection(self):
        self.run_fixture("reflection", """
            cp_reflection_signature cp_reflection_tables cp_reflection_range
            cp_reflection_valid cp_reflection_separate cp_reflection_other_memory cp_reflection_buffer
            cp_reflection_slot cp_reflection_image cp_reflection_reads cp_reflection_prove cp_reflection_submit
        """)

    def test_reserved_buffers_are_marked_before_publication(self):
        create = extract(RESOURCE_C.read_text(), r"^HRESULT d3d12_resource_create_reserved\(.*?^\}")
        self.assertEqual(create.count("vkd3d_va_map_insert("), 1)
        self.assertIn("object->res.sparse = true;", create)
        self.assertLess(create.index("object->res.sparse = true;"), create.index("vkd3d_va_map_insert("))

    def test_heap_cap(self):
        records = "".join([
            extract(self.header_text, r"^#define CP_VIEW_ROWS .*?^#define CP_VIEW_COUNT [^\n]+"),
            extract(self.header_text, r"^#define VKD3D_BINDLESS_SET_MAX_EXTRA_BINDINGS [^\n]+"),
            extract(self.descriptor_debug_text, r"^#define VKD3D_DESCRIPTOR_DEBUG_NUM_PAD_DESCRIPTORS [^\n]+"),
        ])
        code = "".join([
            extract(self.device_text, r"^uint32_t d3d12_device_get_view_descriptor_buffer_capacity\(.*?^\}"),
            extract(self.device_text, r"^static uint32_t d3d12_device_get_max_view_descriptor_buffer_count\(.*?^\}"),
            extract(self.device_text, r"^uint32_t d3d12_device_get_max_descriptor_heap_size\(.*?^\}"),
            extract(self.workarounds_text, r"^bool d3d12_device_uses_view_versions\(.*?^\}"),
            extract(self.state_text, r"^static uint32_t d3d12_max_descriptor_count_from_heap_type\(.*?^\}"),
        ])
        self.build_and_run("heap_cap", records, code)

        add_binding = extract(self.state_text, r"^static HRESULT vkd3d_bindless_state_add_binding\(.*?^\}")
        self.assertIn(
            "vk_binding->descriptorCount = d3d12_max_descriptor_count_from_heap_type(device, set_info->heap_type);",
            add_binding,
        )
        self.assertNotIn("CP_VIEW_COUNT", add_binding)


if __name__ == "__main__":
    unittest.main()
