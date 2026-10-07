"""Validate the prototype's CSV session without third-party dependencies."""
import csv
import json
import math
import sys
from pathlib import Path


def validate(directory):
    metadata = json.loads((directory / "session.json").read_text())
    assert metadata["schema_version"] == 1
    assert metadata["tick_hz"] == 120
    count = 0
    previous_elapsed = 0.0
    with (directory / "observations.csv").open(newline="") as stream:
        for count, row in enumerate(csv.DictReader(stream), 1):
            assert int(row["schema_version"]) == 1
            assert int(row["tick"]) == count, "Missing or out-of-order tick"
            values = {key: float(row[key]) for key in (
                "sim_seconds", "elapsed_seconds", "x", "y", "z", "yaw_rad", "pitch_rad")}
            assert all(math.isfinite(value) for value in values.values())
            assert abs(values["sim_seconds"] - count / 120) < 1e-5
            assert values["elapsed_seconds"] >= previous_elapsed
            previous_elapsed = values["elapsed_seconds"]
            assert abs(values["x"]) <= 11.701 and abs(values["z"]) <= 11.701
            assert abs(values["pitch_rad"]) <= 1.501
            assert row["shot"] in ("0", "1")
            assert int(row["hit_target"]) in (-1, 0, 1, 2)
            assert row["shot"] == "1" or row["hit_target"] == "-1"
    assert count > 0, "Empty recording"
    truth_rows = 0
    with (directory / "ground_truth.csv").open(newline="") as stream:
        for index, row in enumerate(csv.DictReader(stream)):
            assert int(row["tick"]) == index // 3 + 1
            assert int(row["target_id"]) == index % 3
            assert all(math.isfinite(float(row[key])) for key in ("x", "y", "z", "radius"))
            assert float(row["radius"]) > 0
            truth_rows += 1
    assert truth_rows == count * 3, "Ground truth is not aligned with observations"
    print(f"Valid session: {count} ticks, {count / 120:.2f} simulation seconds")


if __name__ == "__main__":
    if not __debug__:
        sys.exit("Run without -O: validation requires Python assertions enabled")
    if len(sys.argv) != 2:
        sys.exit("Usage: python tools/validate_session.py recordings/session-<id>")
    try:
        validate(Path(sys.argv[1]))
    except (AssertionError, KeyError, ValueError, OSError) as error:
        sys.exit(f"Invalid session: {error}")
