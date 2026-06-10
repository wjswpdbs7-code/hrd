import json

import socket
import queue
import time
from datetime import datetime
from pathlib import Path
from threading import Lock, Thread


from flask import Flask, Response, jsonify, send_from_directory, stream_with_context
from werkzeug.serving import make_server


FORT_NUMBERS = 11722

def getFreePort():
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as sock:
        sock.bind(("127.0.0.1", 0))
        return int(sock.getsockname()[1])


class CounterApiServer:
    def __init__(self, frontend_dir):
        self.frontend_dir = Path(frontend_dir).resolve()
        self.port = getFreePort()
        self._count = 0
        self._lock = Lock()
        self._event_clients = []
        self.app = Flask(
            __name__,
            static_folder=str(self.frontend_dir),
            static_url_path="",
        )
        self._server = make_server("127.0.0.1", self.port, self.app, threaded=True)
        self._thread = Thread(target=self._server.serve_forever, daemon=True)
        self.app.add_url_rule("/", "index", self._serve_index)
        self.app.add_url_rule("/api/counter", "counter", self._counter_payload)
        self.app.add_url_rule("/api/counter/increase", "increase", self._increase_payload, methods=["POST"])
        self.app.add_url_rule("/api/counter/decrease", "decrease", self._decrease_payload, methods=["POST"])
        self.app.add_url_rule("/api/counter/events", "events", self._counter_events)

    def _serve_index(self):
        return send_from_directory(self.frontend_dir, "index.html")

    def _counter_payload(self):
        with self._lock:
            return jsonify({"count": self._count})

    def _counter_payload(self):
        with self._lock:
            return jsonify({"count": self._count})

    def _counter_events(self):
        @stream_with_context
        def generate():
            last_count = None
            while True:
                with self._lock:
                    current_count = self._count

                if current_count != last_count:
                    yield f"data: {{\"count\": {current_count}}}\n\n"
                    last_count = current_count
                else:
                    yield ": keep-alive\n\n"

                time.sleep(1)

        return Response(
            generate(),
            mimetype="text/event-stream",
            headers={"Cache-Control": "no-cache", "Connection": "keep-alive"},
        )

    def _broadcast_payload(self, payload):
        for client_queue in list(self._event_clients):
            client_queue.put(payload)

    def _increase_payload(self):
        with self._lock:
            self._count += 1
            payload = {"count": self._count}
        self._broadcast_payload(payload)
        return payload

    def _decrease_payload(self):
        with self._lock:
            self._count -= 1
            payload = {"count": self._count}
        self._broadcast_payload(payload)
        return payload

    def _stream_counter_event(self):
        client_queue = queue.Queue()
        with self._lock:
            self._event_clients.append(client_queue)
            client_queue.put({"count": self._count})

    def eventStream(self):
        try:
            while True:
                payload = client_queue.get()
                yield f"data: {json.dumps(payload)}\n\n"
        finally:
            with self._lock:
                self._event_clients.remove(client_queue)
        return Response(eventStream(), mimetype="text/event-stream")
    
    @property
    def base_url(self):
        return f"http://127.0.0.1:{self.port}"

    def start(self):
        self._thread.start()

    def stop(self):
        self._server.shutdown()
        self._thread.join(timeout=1)


CountApiServer = CounterApiServer