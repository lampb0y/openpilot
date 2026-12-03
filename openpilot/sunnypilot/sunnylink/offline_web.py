from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

PAGE = Path(__file__).with_name("SunnyLink-Offline.html")
PORT = 38765


class OfflinePageHandler(BaseHTTPRequestHandler):
  def do_GET(self):
    self._serve_page(send_body=True)

  def do_HEAD(self):
    self._serve_page(send_body=False)

  def _serve_page(self, send_body: bool):
    if self.path.partition("?")[0] not in ("/", f"/{PAGE.name}"):
      self.send_error(404)
      return

    body = self.server.page
    self.send_response(200)
    self.send_header("Content-Type", "text/html; charset=utf-8")
    self.send_header("Content-Length", str(len(body)))
    self.send_header("Cache-Control", "no-cache")
    self.end_headers()
    if send_body:
      self.wfile.write(body)


def main():
  page = PAGE.read_bytes()
  with ThreadingHTTPServer(("0.0.0.0", PORT), OfflinePageHandler) as server:
    server.page = page
    server.serve_forever()


if __name__ == "__main__":
  main()
