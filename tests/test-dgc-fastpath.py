"""Exercise DGC zero-preprocess fast path and token-scoped state invalidation without a GPU.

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


class DGCFastpath(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.command_text = COMMAND_C.read_text()

    def test_dgc_fastpath_and_state_invalidation(self):
        code = "".join([
            extract(self.command_text, r"^static HRESULT d3d12_command_signature_query_preprocess_memory_requirements\([^;]*?^\{" + r".*?^\}"),
            extract(self.command_text, r"^static HRESULT d3d12_command_signature_allocate_preprocess_memory_for_list\([^;]*?^\{" + r".*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_clear_signature_state\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_invalidate_dgc_push_data\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_invalidate_dgc_state\(.*?^\}"),
            extract(self.command_text, r"^enum vkd3d_dgc_mode\n\{.*?^\};"),
            extract(self.command_text, r"^static void d3d12_command_list_execute_indirect_state_template_dgc\(.*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "functions.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "dgc" / "fastpath.c"
            subprocess.run([*cc, *flags, "-std=c11", "-Wall", "-Wextra", "-Werror", "-UNDEBUG",
                            "-I", directory, str(source), "-o", str(out / "fastpath")],
                           check=True)
            subprocess.run([str(out / "fastpath")], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
