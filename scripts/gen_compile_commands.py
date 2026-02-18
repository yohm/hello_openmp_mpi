import json
from pathlib import Path

workspace = Path(__file__).resolve().parent.parent

def abs_path(name: str) -> str:
    return str((workspace / name).resolve())

entries = [
    {
        "directory": str(workspace),
        "file": abs_path("sum.cpp"),
        "command": f"clang++ -O2 -std=c++17 -c {abs_path('sum.cpp')}",
    },
    {
        "directory": str(workspace),
        "file": abs_path("sum_omp.cpp"),
        "command": (
            "clang++ -O2 -std=c++17 -Xpreprocessor -fopenmp "
            "-I/opt/homebrew/opt/libomp/include "
            f"-c {abs_path('sum_omp.cpp')}"
        ),
    },
    {
        "directory": str(workspace),
        "file": abs_path("sum_mpi.cpp"),
        "command": f"mpic++ -O2 -std=c++17 -c {abs_path('sum_mpi.cpp')}",
    },
]

output = workspace / "compile_commands.json"
output.write_text(json.dumps(entries, indent=2) + "\n", encoding="utf-8")
print(f"generated {output}")
