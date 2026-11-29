"""Master node for the Distributed Word Count project.

The master splits a text file into chunks, sends one chunk to every worker over TCP
(in parallel using threads), then merges the partial results.

Run workers first (see run_demo.py), then:
    python3 master.py sample.txt 5001 5002 5003
"""
import sys
import socket
import threading
from collections import Counter

from worker import recv_msg, send_msg


def split_text(text, parts):
    """Split text into `parts` chunks on whitespace boundaries so no word is cut in half."""
    words = text.split()
    size = max(1, len(words) // parts)
    chunks = []
    for i in range(parts):
        start = i * size
        end = len(words) if i == parts - 1 else (i + 1) * size
        chunks.append(" ".join(words[start:end]))
    return chunks


def ask_worker(port, chunk, results, index, host="127.0.0.1"):
    try:
        with socket.create_connection((host, port), timeout=10) as conn:
            send_msg(conn, {"cmd": "count", "text": chunk})
            reply = recv_msg(conn)
            results[index] = Counter(reply["counts"])
    except OSError as err:  # worker down: report it instead of crashing silently
        print(f"[master] worker on port {port} failed: {err}")
        results[index] = None


def distributed_word_count(text, ports):
    chunks = split_text(text, len(ports))
    results = [None] * len(ports)
    threads = [
        threading.Thread(target=ask_worker, args=(p, c, results, i))
        for i, (p, c) in enumerate(zip(ports, chunks))
    ]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    if any(r is None for r in results):
        raise RuntimeError("at least one worker failed; result would be incomplete")
    total = Counter()
    for r in results:
        total.update(r)
    return total


if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("Usage: python3 master.py <textfile> <port> [<port> ...]")
        sys.exit(1)
    with open(sys.argv[1], encoding="utf-8") as f:
        text = f.read()
    ports = [int(p) for p in sys.argv[2:]]
    counts = distributed_word_count(text, ports)
    print(f"Total words: {sum(counts.values())}, unique words: {len(counts)}")
    for word, n in counts.most_common(10):
        print(f"{word:15s} {n}")
