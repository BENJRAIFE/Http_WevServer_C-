#!/usr/bin/env python3
print("HTTP/1.0 200 OK\r\n", end="")
print("Content-Type: text/html\n")  # <-- very important header

print("""<!DOCTYPE html>
<html>
  <head>
    <title>CGI POST Result</title>
  </head>
  <body>
    <h2>POST Test OK ✅</h2>
    <p>This is a normal HTML page returned by CGI.</p>
  </body>
</html>""")
