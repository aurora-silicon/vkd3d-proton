"""Exercise Borealis embedded-mutable bindless flags, null payloads and planar copies without a GPU.

Complete definitions are extracted directly from libs/vkd3d/vkd3d_private.h and
libs/vkd3d/state.c. A missing or ambiguous definition fails the test.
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


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class BorealisEmbeddedMutable(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.header_text = PRIVATE_HEADER.read_text()
        cls.state_text = STATE_C.read_text()

    def test_legacy_init_sets_packed_offsets_before_null_payloads(self):
        legacy_init = extract(
            self.state_text,
            r"^static HRESULT vkd3d_bindless_state_init_legacy\([^;]*?^\{" + r".*?^\}",
        )
        null_payload_pos = legacy_init.find("vkd3d_bindless_state_init_null_descriptor_payloads(")
        self.assertNotEqual(null_payload_pos, -1)
        for field in ("packed_raw_buffer_offset", "packed_metadata_offset"):
            with self.subTest(field=field):
                offset_pos = legacy_init.find(f"bindless_state->{field} =")
                self.assertNotEqual(offset_pos, -1)
                self.assertLess(offset_pos, null_payload_pos)

    def test_borealis_embedded_mutable(self):
        enums = extract(self.header_text, r"^enum vkd3d_bindless_flags\n\{.*?^\};")
        code = "".join([
            extract(self.header_text, r"^#define VKD3D_RESOURCE_EMBEDDED_METADATA_OFFSET_LOG2_MASK [^\n]+"),
            extract(self.header_text, r"^#define VKD3D_RESOURCE_EMBEDDED_CACHED_MASK [^\n]+"),
            extract(self.header_text, r"^struct d3d12_desc_split_embedded\n\{.*?^\};"),
            extract(self.header_text, r"^static inline struct d3d12_desc_split_embedded d3d12_desc_decode_embedded_resource_va\(.*?^\}"),
            extract(self.header_text, r"^static inline void d3d12_desc_copy_embedded_resource\(.*?^\}"),
            extract(self.header_text, r"^static inline uint8_t \*vkd3d_bindless_state_get_null_descriptor_payload\(.*?^\}"),
            extract(self.header_text, r"^static inline uint32_t vkd3d_bindless_embedded_mutable_raw_buffer_offset\(.*?^\}"),
            extract(self.state_text, r"^uint32_t vkd3d_bindless_build_mutable_type_list\(.*?^\}"),
            extract(self.state_text, r"^static uint32_t vkd3d_get_descriptor_size_for_type\(.*?^\}"),
            extract(self.state_text, r"^uint32_t vkd3d_bindless_get_mutable_descriptor_type_size\(.*?^\}"),
            extract(self.state_text, r"^static uint32_t vkd3d_bindless_embedded_mutable_packed_metadata_offset\(.*?^\}"),
            extract(self.state_text, r"^static bool vkd3d_bindless_supports_embedded_packed_metadata\(.*?^\}"),
            extract(self.state_text, r"^bool vkd3d_bindless_supports_embedded_mutable_type\(.*?^\}"),
            extract(self.state_text, r"^static uint32_t vkd3d_bindless_state_get_bindless_flags\(.*?^\}"),
            extract(self.state_text, r"^static void vkd3d_bindless_state_init_null_descriptor_payloads\([^;]*?^\{" + r".*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "enums.h").write_text(enums)
            (out / "functions.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "state" / "borealis_embedded_mutable.c"
            subprocess.run([*cc, *flags, "-std=c11", "-Wall", "-Wextra",
                            "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                            "-I", directory, str(source),
                            "-o", str(out / "borealis_embedded_mutable")],
                           check=True)
            subprocess.run([str(out / "borealis_embedded_mutable")], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
