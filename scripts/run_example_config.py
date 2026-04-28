#!/usr/bin/env python3

import argparse
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

try:
    from PIL import Image
except ImportError:
    print("ERROR: Pillow is required. Install with: pip install Pillow", file=sys.stderr)
    sys.exit(1)


def image_to_txt_24x24(image_path: Path, output_txt_path: Path) -> None:
    image = Image.open(image_path).convert("L")

    if hasattr(Image, "Resampling"):
        resized = image.resize((24, 24), Image.Resampling.BILINEAR)
    else:
        resized = image.resize((24, 24), Image.BILINEAR)

    pixels = list(resized.getdata())
    with output_txt_path.open("w", encoding="utf-8") as file:
        for row in range(24):
            start = row * 24
            end = start + 24
            row_values = pixels[start:end]
            file.write(",".join(str(int(value)) for value in row_values) + "\n")


def build_driver(src_dir: Path, output_binary: Path) -> None:
    compiler = shutil.which("g++")
    if compiler is None:
        raise RuntimeError("g++ not found in PATH")

    command = [
        compiler,
        "-std=c++17",
        "-O2",
        "-o",
        str(output_binary),
        str(src_dir / "inference_driver.cpp"),
        str(src_dir / "classifier_cascade.cpp"),
        str(src_dir / "adaboost.cpp"),
        str(src_dir / "config.cpp"),
        str(src_dir / "feature_gen.cpp"),
    ]

    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode != 0:
        raise RuntimeError(
            "Driver build failed\n"
            f"CMD: {' '.join(command)}\n"
            f"STDOUT:\n{result.stdout}\n"
            f"STDERR:\n{result.stderr}"
        )


def run_driver(binary_path: Path, config_dir: Path, image_txt_path: Path) -> int:
    command = [str(binary_path), str(config_dir), str(image_txt_path)]
    result = subprocess.run(command, text=True)
    return result.returncode


def main() -> int:
    script_dir = Path(__file__).resolve().parent
    repo_root = script_dir.parent
    src_dir = repo_root / "training" / "src"
    config_default = src_dir / "config"
    binary_default = src_dir / ("inference_driver.exe" if os.name == "nt" else "inference_driver")

    parser = argparse.ArgumentParser(
        description="Quick test runner for training/src/config on a single image"
    )
    parser.add_argument("--image", required=True, help="Path to input image (jpg/png/etc.)")
    parser.add_argument(
        "--config-dir",
        default=str(config_default),
        help="Directory containing cascade.cfg and config_<stage>.txt",
    )
    parser.add_argument(
        "--binary",
        default=str(binary_default),
        help="Path to output or existing inference driver binary",
    )
    parser.add_argument(
        "--skip-build",
        action="store_true",
        help="Skip building and run existing binary",
    )

    args = parser.parse_args()
    image_path = Path(args.image).resolve()
    config_dir = Path(args.config_dir).resolve()
    binary_path = Path(args.binary).resolve()

    if not image_path.exists():
        print(f"ERROR: image not found: {image_path}", file=sys.stderr)
        return 1

    if not (config_dir / "cascade.cfg").exists():
        print(f"ERROR: cascade.cfg not found under {config_dir}", file=sys.stderr)
        return 1

    fd, tmp_txt = tempfile.mkstemp(prefix="cascade_input_", suffix=".txt")
    os.close(fd)
    tmp_txt_path = Path(tmp_txt)

    try:
        image_to_txt_24x24(image_path, tmp_txt_path)

        if not args.skip_build:
            build_driver(src_dir, binary_path)

        if not binary_path.exists():
            print(f"ERROR: binary not found: {binary_path}", file=sys.stderr)
            return 1

        print(f"Using config dir: {config_dir}")
        print(f"Using binary: {binary_path}")
        print(f"Temporary image txt: {tmp_txt_path}")

        return run_driver(binary_path, config_dir, tmp_txt_path)
    finally:
        try:
            tmp_txt_path.unlink(missing_ok=True)
        except Exception:
            pass


if __name__ == "__main__":
    sys.exit(main())
