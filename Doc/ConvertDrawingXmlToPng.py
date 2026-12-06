#!/usr/bin/env python3
"""
Searches a start directory and, recursively, all its subdirectories for XML
files. If the root element of an XML file is "Drawing", the file is converted
to a PNG file by invoking the ZSAppDraw application:

    ZSAppDraw ConvertXmlToPng XmlFile=<BaseNameOfXmlFile>

The start directory is taken from the optional positional argument
"start_dir". If omitted, the current directory is used.

The application is located as follows:
  1. If --zsdraw <path> or the environment variable ZSDRAW is given, that
     path is used.
  2. Otherwise "ZSAppDraw" is searched (PATH). If not found, "ZSAppDrawd"
     (debug build) is searched.
  3. If none is found, an error is reported.
"""

import argparse
import os
import shutil
import subprocess
import sys
import xml.etree.ElementTree as ET

APP_NAMES = ["ZSAppDraw", "ZSAppDrawd"]


def find_application(explicit_path):
    """Returns the path of the ZSAppDraw executable or None if not found."""
    if explicit_path:
        return shutil.which(explicit_path)
    for name in APP_NAMES:
        found = shutil.which(name)
        if found:
            return found
    return None


def get_root_tag(file_path):
    """Returns the root element tag of the XML file or None if it cannot be parsed."""
    try:
        root = ET.parse(file_path).getroot()
    except (ET.ParseError, OSError) as ex:
        print(f"Skipping '{file_path}': {ex}")
        return None
    # Strip a possible namespace "{ns}Drawing" -> "Drawing"
    return root.tag.rsplit("}", 1)[-1]


def convert_file(app_path, dir_path, file_name):
    """Invokes ZSAppDraw for the given XML file. The working directory is the
    directory containing the file so that the base name resolves correctly."""
    cmd = [app_path, "ConvertXmlToPng", f"XmlFile={file_name}"]
    print(f"Converting '{os.path.join(dir_path, file_name)}'")
    try:
        result = subprocess.run(cmd, cwd=dir_path, check=False)
    except OSError as ex:
        print(f"Failed to start '{app_path}': {ex}")
        return False
    if result.returncode != 0:
        print(f"{os.path.basename(app_path)} returned {result.returncode} for '{file_name}'")
        return False
    return True


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("start_dir", nargs="?", default=os.getcwd(),
                        help="Directory to start the search in (default: current directory).")
    parser.add_argument("--zsdraw", default=os.environ.get("ZSDRAW"),
                        help="Explicit path to the ZSAppDraw executable.")
    args = parser.parse_args()

    app_path = find_application(args.zsdraw)
    if app_path is None:
        if args.zsdraw:
            print(f"Error: Application '{args.zsdraw}' not found.", file=sys.stderr)
        else:
            print(f"Error: Neither '{APP_NAMES[0]}' nor '{APP_NAMES[1]}' was found. "
                  "Add the directory of the binary to PATH or use --zsdraw <path>.",
                  file=sys.stderr)
        return 2

    start_dir = os.path.abspath(args.start_dir)
    if not os.path.isdir(start_dir):
        print(f"Error: Start directory '{start_dir}' does not exist.", file=sys.stderr)
        return 2

    print(f"Using application '{app_path}'")

    num_converted = 0
    num_failed = 0

    # os.walk processes the start directory first, then each subdirectory recursively.
    for dir_path, dir_names, file_names in os.walk(start_dir):
        dir_names.sort()
        for file_name in sorted(file_names):
            if not file_name.lower().endswith(".xml"):
                continue
            file_path = os.path.join(dir_path, file_name)
            if get_root_tag(file_path) != "Drawing":
                continue
            if convert_file(app_path, dir_path, os.path.basename(file_path)):
                num_converted += 1
            else:
                num_failed += 1

    print(f"Done. Converted: {num_converted}, Failed: {num_failed}")
    return 1 if num_failed > 0 else 0


if __name__ == "__main__":
    sys.exit(main())