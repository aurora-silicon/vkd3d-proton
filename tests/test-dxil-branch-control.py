"""Exercise DXIL branch-control metadata handling without a GPU.

Extracts vkd3d_quirk_mapping and vkd3d_dxil_converter_set_quirks directly from
libs/vkd3d-shader/dxil.c and runs against the real dxil_spirv_c.h header. When
VKD3D_BUILD_DIR points at a native Linux meson build directory, also links
tests/dxil/branch_control_e2e.c against libvkd3d-shader.a and libdxil-spirv.a
to verify emitted SPIR-V OpLoopMerge/OpSelectionMerge control masks end to end.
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
DXIL_C = REPO / "libs" / "vkd3d-shader" / "dxil.c"
SHADER_H = REPO / "include" / "vkd3d_shader.h"
DXIL_SPIRV_DIR = REPO / "subprojects" / "dxil-spirv"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


def extract_defines(text, prefix):
    lines = [line for line in text.splitlines() if re.match(rf"^#define {prefix}\w+\s+", line)]
    if not lines:
        raise ValueError(f"Expected #define lines for {prefix}")
    return "\n".join(lines) + "\n"


class DxilBranchControl(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dxil_text = DXIL_C.read_text()
        cls.shader_h_text = SHADER_H.read_text()

    def test_branch_control_quirks(self):
        records = "".join([
            extract_defines(self.shader_h_text, "VKD3D_SHADER_QUIRK_"),
            "typedef uint64_t vkd3d_shader_quirks_t;\n",
            extract(self.shader_h_text, r"^enum vkd3d_shader_interface_flag\n\{.*?^\};"),
        ])
        code = "".join([
            extract(self.dxil_text, r"^static const struct vkd3d_quirk_to_dxil_mapping\n\{.*?^\};"),
            extract(self.dxil_text, r"^static bool vkd3d_dxil_converter_set_quirks\(.*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "records.h").write_text(records)
            (out / "functions.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "dxil" / "branch_control.c"
            subprocess.run([
                *cc, *flags,
                "-std=c11", "-UNDEBUG",
                "-Wall", "-Wextra", "-Wvla", "-Wdeclaration-after-statement",
                "-Wno-missing-field-initializers", "-Wno-unused-parameter",
                "-I", directory,
                "-I", str(DXIL_SPIRV_DIR),
                str(source), "-o", str(out / "branch_control"),
            ], check=True)
            subprocess.run([str(out / "branch_control")], cwd=out, check=True)

        # Ensure DXIL_SPV_OPTION_BRANCH_CONTROL is configured in exactly one place so
        # no second add_option() call can overwrite force_loop or use_shader_metadata.
        self.assertEqual(self.dxil_text.count("DXIL_SPV_OPTION_BRANCH_CONTROL"), 1)

        set_options = extract(self.dxil_text, r"^static int vkd3d_dxil_converter_set_options\(.*?^\}")
        self.assertIn("vkd3d_dxil_converter_set_quirks(", set_options)

    def test_e2e_spirv_metadata(self):
        build_dir_env = os.environ.get("VKD3D_BUILD_DIR")
        if not build_dir_env:
            self.skipTest("VKD3D_BUILD_DIR not set")

        build_dir = Path(build_dir_env).resolve()
        dxbc_spv_candidates = [
            build_dir / "subprojects" / "dxbc-spirv" / "libdxbc_spv.a",
            build_dir / "subprojects" / "dxil-spirv" / "subprojects" / "dxbc-spirv" / "libdxbc_spv.a",
        ]
        dxbc_spv_lib = next((p for p in dxbc_spv_candidates if p.is_file()), dxbc_spv_candidates[0])
        libs = [
            build_dir / "libs" / "vkd3d-shader" / "libvkd3d-shader.a",
            build_dir / "libs" / "vkd3d-common" / "libvkd3d_common.a",
            build_dir / "subprojects" / "dxil-spirv" / "libdxil-spirv.a",
            build_dir / "subprojects" / "dxil-spirv" / "libdxbc_spv_module.a",
            dxbc_spv_lib,
        ]
        for lib in libs:
            self.assertTrue(lib.is_file(), f"Missing built library: {lib}")

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "dxil" / "branch_control_e2e.c"
            subprocess.run([
                *cc, *flags,
                "-std=c11", "-UNDEBUG", "-D_GNU_SOURCE",
                "-Wall", "-Wextra", "-Wvla", "-Wdeclaration-after-statement",
                "-Wno-missing-field-initializers", "-Wno-unused-parameter",
                "-I", str(build_dir / "include"),
                "-I", str(REPO / "include"),
                "-I", str(REPO / "include" / "private"),
                "-I", str(REPO / "khronos" / "Vulkan-Headers" / "include"),
                "-I", str(REPO / "khronos" / "SPIRV-Headers" / "include"),
                str(source),
                *(str(lib) for lib in libs),
                "-lstdc++", "-lpthread", "-ldl", "-lm",
                "-o", str(out / "branch_control_e2e"),
            ], check=True)
            subprocess.run([str(out / "branch_control_e2e")], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
