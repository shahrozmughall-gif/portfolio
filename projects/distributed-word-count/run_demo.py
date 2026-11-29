"""One-command demo: starts 3 workers, runs the master, checks the answer against a
normal single-process count, and shuts the workers down.

Run:  python3 run_demo.py
"""
import re
import socket
import struct
import subprocess
import sys
import time
from collections import Counter

from master import distributed_word_count
from worker import send_msg, recv_msg

PORTS = [5001, 5002, 5003]

SAMPLE = (
    "Parallel computing uses many processors at the same time. "
    "Distributed computing uses many computers connected by a network. "
    "A distributed system can be faster and more reliable than a single machine. "
) * 2000


def wait_for(port):
    for _ in range(50):
        try:
            socket.create_connection(("127.0.0.1", port), timeout=0.2).close()
            return
        except OSError:
            time.sleep(0.1)
    raise RuntimeError(f"worker {port} did not start")


def main():
    procs = [subprocess.Popen([sys.executable, "worker.py", str(p)]) for p in PORTS]
    try:
        for p in PORTS:
            wait_for(p)
        t0 = time.time()
        distributed = distributed_word_count(SAMPLE, PORTS)
        elapsed = time.time() - t0
        expected = Counter(re.findall(r"[a-z']+", SAMPLE.lower()))
        print(f"Distributed total words : {sum(distributed.values())} (in {elapsed:.3f} s)")
        print(f"Single-process total    : {sum(expected.values())}")
        print("Results match           :", "YES" if distributed == expected else "NO")
        print("Top 5 words             :", distributed.most_common(5))
    finally:
        for p in PORTS:
            try:
                with socket.create_connection(("127.0.0.1", p), timeout=1) as c:
                    send_msg(c, {"cmd": "shutdown"})
                    recv_msg(c)
            except OSError:
                pass
        for pr in procs:
            pr.wait(timeout=5)


if __name__ == "__main__":
    main()
