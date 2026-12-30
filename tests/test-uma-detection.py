"""Exercise d3d12_device_is_uma() across UMA and discrete Vulkan memory topologies.

The definition of d3d12_device_is_uma() is extracted directly from
libs/vkd3d/device.c so the test compiles and runs without a GPU.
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
DEVICE_C = REPO / "libs" / "vkd3d" / "device.c"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


class UmaDetection(unittest.TestCase):
    def test_uma_topologies(self):
        device_text = DEVICE_C.read_text()
        code = extract(device_text, r"^bool d3d12_device_is_uma\(.*?^\}")

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "uma_func.h").write_text(code)

            cc = shlex.split(os.environ.get("CC", "cc"))
            flags = shlex.split(os.environ.get("CFLAGS", "-O1"))
            source = TESTS / "memory" / "uma_detection.c"
            subprocess.run([*cc, *flags, "-std=c11", "-Wall", "-Wextra",
                            "-Werror", "-UNDEBUG",
                            "-I", directory, str(source),
                            "-o", str(out / "uma_detection")],
                           check=True)
            subprocess.run([str(out / "uma_detection")], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
