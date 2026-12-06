import argparse
import os
import signal
import subprocess
import sys
import time

from pathlib import Path
from urllib.request import urlopen


TUI_DIR = Path(__file__).resolve().parents[2]

HOST = "127.0.0.1"
PORT = 18080
HEALTH_URL = f"http://{HOST}:{PORT}/healthz"


def is_ready():
    try:
        with urlopen(HEALTH_URL, timeout=1) as response:
            return response.status == 200
    except Exception:
        return False


def start_server(state_dir):
    state_dir.mkdir(parents=True, exist_ok=True)

    pid_file = state_dir / "mock_server.pid"
    log_file = state_dir / "mock_server.log"

    if pid_file.exists():
        raise RuntimeError(
            "PID file already exists. Check the previous server."
        )

    if is_ready():
        raise RuntimeError(
            f"Port {PORT} is already occupied by a server"
        )

    command = [
        sys.executable,
        "-u",
        "-c",
        (
            "from mock.mock_server import "
            "Handler, HTTPServer, seed_test_data; "
            "seed_test_data(); "
            f"HTTPServer(('{HOST}', {PORT}), "
            "Handler).serve_forever()"
        ),
    ]

    with log_file.open("w") as log:
        process = subprocess.Popen(
            command,
            cwd=TUI_DIR,
            stdin=subprocess.DEVNULL,
            stdout=log,
            stderr=subprocess.STDOUT,
            start_new_session=True,
        )

    pid_file.write_text(str(process.pid))

    try:
        for _ in range(50):
            if process.poll() is not None:
                raise RuntimeError(
                    f"Mock server exited. See {log_file}"
                )

            if is_ready():
                print(
                    f"Mock server started: PID={process.pid}"
                )
                return

            time.sleep(0.2)

        raise RuntimeError(
            f"Mock server startup timed out. See {log_file}"
        )

    except BaseException:
        if process.poll() is None:
            process.terminate()

            try:
                process.wait(timeout=5)
            except subprocess.TimeoutExpired:
                process.kill()
                process.wait()

        pid_file.unlink(missing_ok=True)
        raise


def stop_server(state_dir):
    pid_file = state_dir / "mock_server.pid"

    if not pid_file.exists():
        print("Mock server is not running")
        return

    pid = int(pid_file.read_text())

    try:
        # Verify process identity before stopping it.
        cmdline = Path(f"/proc/{pid}/cmdline").read_bytes()

        if b"from mock.mock_server import" not in cmdline:
            raise RuntimeError(
                "PID does not belong to the mock server"
            )

        os.kill(pid, signal.SIGTERM)
        print(f"Mock server stopped: PID={pid}")

    except (ProcessLookupError, FileNotFoundError):
        print("Mock server has already stopped")

    pid_file.unlink(missing_ok=True)


def main():
    parser = argparse.ArgumentParser()

    parser.add_argument(
        "action",
        choices=["start", "stop"],
    )

    parser.add_argument(
        "state_dir",
        type=Path,
    )

    args = parser.parse_args()

    if args.action == "start":
        start_server(args.state_dir)
    else:
        stop_server(args.state_dir)


if __name__ == "__main__":
    main()
