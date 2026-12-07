"""Install the bundled Dashy wheels into a checkout-independent cache."""

import hashlib
import platform
import subprocess
import sys
from importlib.util import find_spec
from pathlib import Path
from tempfile import TemporaryDirectory


def main() -> None:
  if find_spec("aiohttp") is not None or sys.version_info[:2] != (3, 12) or platform.machine() != "aarch64":
    return

  wheels = sorted(Path(__file__).with_name("wheels").glob("*.whl"))
  if not wheels:
    raise RuntimeError("Dashy wheel bundle is missing")

  digest = hashlib.sha256()
  for wheel in wheels:
    digest.update(wheel.name.encode())
    digest.update(hashlib.sha256(wheel.read_bytes()).digest())
  cache = Path("/data/dashy-deps")
  target = cache / digest.hexdigest()
  if not target.is_dir():
    cache.mkdir(exist_ok=True)
    with TemporaryDirectory(dir=cache) as tmp:
      staging = Path(tmp) / "site"
      subprocess.run(
        [sys.executable, "-m", "pip", "--isolated", "--disable-pip-version-check",
         "install", "--no-index", "--no-deps", "--no-compile", "--target", str(staging), *map(str, wheels)],
        check=True, stdout=sys.stderr,
      )
      try:
        staging.rename(target)
      except OSError:
        if not target.is_dir():
          raise
  print(target)


if __name__ == "__main__":
  main()
