import random
import sys
from pathlib import Path


def write_files(directory: Path, file_count: int, line_count: int) -> None:
    for file_index in range(file_count):
        path = directory / f"dir{file_index % 50}" / f"file{file_index}.txt"
        path.parent.mkdir(parents=True, exist_ok=True)
        with path.open("w") as file:
            for _ in range(line_count):
                number = random.randrange(1_000_000)
                word = "needle" if number < 1000 else number
                file.write(f"the quick brown fox jumps over the lazy dog {word}\n")


random.seed(1)
output = Path(sys.argv[1])
write_files(output / "small", 20_000, 30)
write_files(output / "medium", 2_000, 2_000)
write_files(output / "big", 1, 4_000_000)