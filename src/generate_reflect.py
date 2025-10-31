import sys
from pathlib import Path

src_dir = Path(sys.argv[1])
output_path = Path(sys.argv[2])
input_paths = [Path(x) for x in sys.argv[3:]]

out = """/*
    THIS FILE IS AUTO-GENERATED. DO NOT EDIT.
*/"""
class_names = []

for input_path in input_paths:
    if input_path.is_absolute():
        input_path = input_path.relative_to(src_dir)
    input_path_abs = src_dir / input_path
    for line in input_path_abs.read_text().splitlines():
        line = line.strip()
        if line.startswith("//"): continue
        if not line.startswith("REGISTER_CLASS"):
            continue
        line = line[len("REGISTER_CLASS"):].strip("();")
        args = list(map(str.strip, line.split(",")))
        class_name = args[0]
        class_names.append(class_name)

    out += f'#include "{input_path.as_posix()}"\n'

out += "\nvoid ClassDB::register_all_classes() {\n"
for class_name in class_names:
    out += f"    register_class<{class_name}>();\n"
out += "}\n"

output_path.write_text(out)