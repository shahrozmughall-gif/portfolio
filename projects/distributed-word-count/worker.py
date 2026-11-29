"""Worker node for the Distributed Word Count project.

A worker listens on a TCP port, receives a chunk of text from the master,
counts the words and sends the result back.

Run:  python3 worker.py 5001
"""
import json
import re
import socket
import struct
import sys
from collections import Counter


def recv_exact(conn, n):
    data = b""
    while len(data) < n:
        part = conn.recv(n - len(data))
        if not part:
            raise ConnectionError("connection closed early")
        data += part
    return data


def recv_msg(conn):
    size = struct.unpack("!I", recv_exact(conn, 4))[0]  # 4-byte length prefix
    return json.loads(recv_exact(conn, size).decode("utf-8"))


def send_msg(conn, obj):
    payload = json.dumps(obj).encode("utf-8")
    conn.sendall(struct.pack("!I", len(payload)) + payload)


def count_words(text):
    return Counter(re.findall(r"[a-z']+", text.lower()))


def serve(port, host="127.0.0.1"):
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as srv:
        srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        srv.bind((host, port))
        srv.listen()
        print(f"[worker {port}] ready", flush=True)
        while True:
            conn, _ = srv.accept()
            with conn:
                try:
                    msg = recv_msg(conn)
                except (ConnectionError, struct.error, ValueError):
                    continue  # e.g. a port-check that connects and closes: ignore and keep serving
                if msg.get("cmd") == "shutdown":
                    send_msg(conn, {"status": "bye"})
                    print(f"[worker {port}] shutting down", flush=True)
                    return
                counts = count_words(msg["text"])
                send_msg(conn, {"status": "ok", "counts": counts})
                print(f"[worker {port}] processed {sum(counts.values())} words", flush=True)


if __name__ == "__main__":
    serve(int(sys.argv[1]) if len(sys.argv) > 1 else 5001)
