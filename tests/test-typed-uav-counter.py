"""Exercise typed UAV counter descriptor selection, binding, and creation without a GPU.

Complete definitions are extracted directly from libs/vkd3d/vkd3d_private.h,
libs/vkd3d/state.c, and libs/vkd3d/resource.c. A missing or ambiguous
definition fails the test.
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
STATE_C = REPO / "libs" / "vkd3d" / "state.c"
RESOURCE_C = REPO / "libs" / "vkd3d" / "resource.c"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class TypedUAVCounter(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.header_text = PRIVATE_HEADER.read_text()
        cls.state_text = STATE_C.read_text()
        cls.resource_text = RESOURCE_C.read_text()

    def test_heap_init_sets_typed_uav_counter_flag(self):
        heap_init = extract(
            self.state_text,
            r"^static HRESULT vkd3d_bindless_state_init_heap\([^;]*?^\{" + r".*?^\}",
        )
        self.assertIn(
            "if (bindless_state->heap.uav_counter_embedded_offset == 0)\n"
            "        bindless_state->flags |= VKD3D_BINDLESS_TYPED_UAV_COUNTER;",
            heap_init,
        )

    def test_typed_uav_counter_paths(self):
        enums = extract(self.header_text, r"^enum vkd3d_bindless_flags\n\{.*?^\};")
        code = "".join([
            extract(self.header_text, r"^#define VKD3D_RESOURCE_EMBEDDED_METADATA_OFFSET_LOG2_MASK [^\n]+"),
            extract(self.header_text, r"^#define VKD3D_RESOURCE_EMBEDDED_CACHED_MASK [^\n]+"),
            extract(self.header_text, r"^struct d3d12_desc_split_embedded\n\{.*?^\};"),
            extract(self.header_text, r"^static inline struct d3d12_desc_split_embedded d3d12_desc_decode_embedded_resource_va\(.*?^\}"),
            extract(self.resource_text, r"^static void vkd3d_create_buffer_uav_embedded\([^;]*?^\{" + r".*?^\}"),
            extract(self.header_text, r"^static inline bool d3d12_device_use_typed_uav_counter\(.*?^\}"),
            extract(self.state_text, r"^static uint32_t vkd3d_bindless_state_get_bindless_flags\(.*?^\}"),
            extract(self.state_text, r"^static void d3d12_root_signature_init_srv_uav_binding\([^;]*?^\{" + r".*?^\}"),
            extract(self.resource_text, r"^static void vkd3d_create_buffer_uav\([^;]*?^\{" + r".*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "enums.h").write_text(enums)
            (out / "functions.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "state" / "typed_uav_counter.c"
            subprocess.run([*cc, *flags, "-std=c11", "-Wall", "-Wextra",
                            "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                            "-I", directory, str(source),
                            "-o", str(out / "typed_uav_counter")],
                           check=True)
            subprocess.run([str(out / "typed_uav_counter")], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
