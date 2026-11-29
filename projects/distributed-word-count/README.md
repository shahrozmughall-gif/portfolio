# Distributed Word Count (Python sockets)

**Course:** Parallel and Distributed Computing / Computer Networks

A small master-worker distributed system. The master splits a text into chunks and sends each chunk to a worker process over TCP. Each worker counts its words and returns the result, and the master merges them.

## Files
- `worker.py`: worker node (TCP server, counts words in a chunk)
- `master.py`: master node (splits text, contacts all workers in parallel threads, merges counts)
- `run_demo.py`: starts 3 workers on localhost, runs the master, checks the result against a normal single-process count, then shuts the workers down

## Run
```
python3 run_demo.py
```
To use it on separate machines, start `worker.py` on each machine (change the host in `worker.py` from `127.0.0.1` to `0.0.0.0`) and pass their IP addresses and ports to the master.

## Ideas covered
Message passing, length-prefixed messages over TCP, partitioning work, merging partial results, failure handling (master reports a failed worker instead of returning wrong totals).
