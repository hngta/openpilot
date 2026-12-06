from http import HTTPStatus
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path


OFFLINE_HTML = Path(__file__).with_name("SunnyLink-Offline.html")
PORT = 8766


class OfflinePageHandler(BaseHTTPRequestHandler):
  def do_GET(self) -> None:
    self._serve_page()

  def do_HEAD(self) -> None:
    self._serve_page()

  def _serve_page(self) -> None:
    if self.path.partition("?")[0] != "/":
      self.send_error(HTTPStatus.NOT_FOUND)
      return

    self.send_response(HTTPStatus.OK)
    self.send_header("Content-Type", "text/html; charset=utf-8")
    self.send_header("Content-Length", str(len(self.server.page)))
    self.send_header("Cache-Control", "no-store")
    self.end_headers()
    if self.command == "GET":
      self.wfile.write(self.server.page)


def main() -> None:
  page = OFFLINE_HTML.read_bytes()
  with ThreadingHTTPServer(("0.0.0.0", PORT), OfflinePageHandler) as server:
    server.page = page
    server.serve_forever()
