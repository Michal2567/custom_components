from pathlib import Path
import base64
import subprocess

root = Path(__file__).resolve().parents[1]
build = root / "build"
build.mkdir(exist_ok=True)
exe = build / "sim.exe"
subprocess.run(["g++", "-std=c++17", "-O2", "-Wall", "-Wextra", "-Icomponents/wave_light",
                "tests/sim.cpp", "-o", str(exe)], cwd=root, check=True)
frames = bytes.fromhex(subprocess.check_output([str(exe)]).decode("ascii"))
assert len(frames) == 141 * 451 * 3
html = (root / "tests/preview.template.html").read_text(encoding="utf-8")
(root / "simulace.html").write_text(html.replace("@DATA@", base64.b64encode(frames).decode()), encoding="utf-8")
print("OK: 1353 frames, 141 pixels per frame")
