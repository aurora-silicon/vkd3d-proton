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
COMMAND_C = REPO / "libs" / "vkd3d" / "command.c"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class CyberpunkOverlap(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.header_text = PRIVATE_HEADER.read_text()
        cls.command_text = COMMAND_C.read_text()

    def run_fixture(self, name, functions):
        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            if name == "reflection":
                records = extract(self.header_text, r"^struct cp_reflection_record\n\{.*?^\};")
            else:
                records = extract(self.header_text, r"^#define CP_VIEW_ROWS .*?^struct cp_view_record\n\{.*?^\};")
            (out / "records.h").write_text(records)
            code = "".join(extract(self.command_text, rf"^static [^\n(]+\b{fn}\(.*?^\}}")
                           for fn in functions.split())
            (out / "functions.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "cyberpunk" / f"{name}.c"
            subprocess.run([*cc, *flags, "-std=c11", "-UNDEBUG", "-I", directory,
                            str(source), "-o", str(out / name)], check=True)
            subprocess.run([str(out / name)], cwd=out, check=True)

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
            cp_reflection_valid cp_reflection_separate cp_reflection_buffer
            cp_reflection_slot cp_reflection_image cp_reflection_reads cp_reflection_prove cp_reflection_submit
        """)


if __name__ == "__main__":
    unittest.main()
