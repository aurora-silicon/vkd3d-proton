"""Exercise unused RT extension pruning without a game or GPU.

Complete function definitions are extracted directly from libs/vkd3d/vkd3d_private.h,
libs/vkd3d/device.c, and libs/vkd3d/acceleration_structure.c. A missing or ambiguous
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
DEVICE_C = REPO / "libs" / "vkd3d" / "device.c"
AS_C = REPO / "libs" / "vkd3d" / "acceleration_structure.c"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class RTExtensionGating(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.header_text = PRIVATE_HEADER.read_text()
        cls.device_text = DEVICE_C.read_text()
        cls.as_text = AS_C.read_text()

    def test_rt_extension_gating(self):
        code = "".join([
            extract(self.header_text, r"^static inline void vk_prepend_struct\(.*?^\}"),
            extract(self.header_text, r"^static inline void vk_remove_struct\(.*?^\}"),
            extract(self.device_text, r"^static bool vkd3d_physical_device_supports_required_subgroup_size_for_stage\(.*?^\}"),
            extract(self.device_text, r"^static D3D_SHADER_MODEL vkd3d_parse_shader_model_override\(.*?^\}"),
            extract(self.device_text, r"^static D3D_SHADER_MODEL vkd3d_physical_device_max_shader_model\(.*?^\}"),
            extract(self.device_text, r"^static bool vkd3d_create_info_requests_extension\(.*?^\}"),
            extract(self.device_text, r"^static bool vkd3d_should_enable_rt_position_fetch\(.*?^\}"),
            extract(self.device_text, r"^static bool vkd3d_should_enable_rt_invocation_reorder\(.*?^\}"),
            extract(self.device_text, r"^static void vkd3d_prune_unused_rt_extensions\(.*?^\}"),
            extract(self.as_text, r"^static VkBuildAccelerationStructureFlagsKHR d3d12_build_flags_to_vk\(.*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "functions.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "rt" / "extension_gating.c"
            subprocess.run([*cc, *flags, "-std=c11", "-Wall", "-Wextra", "-Werror", "-UNDEBUG",
                            "-I", directory, str(source), "-o", str(out / "extension_gating")],
                           check=True)
            subprocess.run([str(out / "extension_gating")], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
