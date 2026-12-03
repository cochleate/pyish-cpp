#!/usr/bin/env python3

import json
import time


def make_record(index: int) -> dict:
    return {
        "id": index,
        "name": f"record-{index}",
        "active": index % 3 != 0,
        "score": index * 1.5,
        "tags": [
            "extensions",
            "marshal",
            f"tag-{index % 17}",
        ],
        "values": [index * 10 + i for i in range(8)],
        "metrics": {
            "mean": index * 0.125,
            "enabled": index % 2 == 0,
            "count": index * 3,
        },
        "note": None if index % 5 == 0 else "payload",
    }


def make_payload() -> dict:
    records = [make_record(i) for i in range(2000)]
    return {
        "type": "benchmark-payload",
        "version": 1,
        "ok": True,
        "records": records,
        "meta": {
            "source": "pyish-json-benchmark",
            "owner": "python-extension-bridge",
            "record_count": len(records),
        },
    }


def benchmark(fn, iterations: int) -> float:
    start = time.perf_counter()
    for _ in range(iterations):
        fn()
    end = time.perf_counter()
    return (end - start) * 1000.0


def mib_per_second(num_bytes: int, iterations: int, total_ms: float) -> float:
    total_bytes = float(num_bytes) * float(iterations)
    seconds = total_ms / 1000.0
    return (total_bytes / (1024.0 * 1024.0)) / seconds if seconds > 0 else 0.0


def main() -> None:
    payload = make_payload()
    encoded = json.dumps(payload, separators=(",", ":"))
    payload_bytes = len(encoded.encode("utf-8"))

    dump_iterations = 50
    load_iterations = 50

    dump_ms = benchmark(
        lambda: json.dumps(payload, separators=(",", ":")),
        dump_iterations,
    )
    load_ms = benchmark(lambda: json.loads(encoded), load_iterations)

    decoded = json.loads(encoded)

    print("module: python-json")
    print(f"payload bytes: {payload_bytes}")
    print(f"decoded type: {type(decoded).__name__}")
    print(
        f"dump iterations: {dump_iterations}, "
        f"total ms: {dump_ms:.3f}, "
        f"avg ms: {dump_ms / dump_iterations:.3f}, "
        f"MiB/s: {mib_per_second(payload_bytes, dump_iterations, dump_ms):.3f}"
    )
    print(
        f"load iterations: {load_iterations}, "
        f"total ms: {load_ms:.3f}, "
        f"avg ms: {load_ms / load_iterations:.3f}, "
        f"MiB/s: {mib_per_second(payload_bytes, load_iterations, load_ms):.3f}"
    )


if __name__ == "__main__":
    main()
