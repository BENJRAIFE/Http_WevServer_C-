
#!/usr/bin/env python3
# Simple CGI Script in Python
# Save as: test.py
# Make executable: chmod +x test.py

import cgi
import cgitb
import os
import datetime

# Enable CGI error reporting
cgitb.enable()


print("""<!DOCTYPE html>
<html>
<head>
    <title>Python CGI Test</title>
    <style>
        body { font-family: Arial, sans-serif; margin: 20px; }
        .info { background: #f0f0f0; padding: 10px; margin: 10px 0; }
        .success { color: green; }
        .param { background: #e7f3ff; padding: 5px; margin: 2px 0; }
    </style>
</head>
<body>""")

print('<h1 class="success"> Python CGI Script Working!</h1>')
print(f'<p><strong>Timestamp:</strong> {datetime.datetime.now()}</p>')

# Environment info
print('<div class="info">')
print('<h2>Server Environment:</h2>')
print(f'<p><strong>Python Version:</strong> {os.sys.version}</p>')
print(f'<p><strong>Script Name:</strong> {os.environ.get("SCRIPT_NAME", "N/A")}</p>')
print(f'<p><strong>Request Method:</strong> {os.environ.get("REQUEST_METHOD", "N/A")}</p>')
print(f'<p><strong>Query String:</strong> {os.environ.get("QUERY_STRING", "N/A")}</p>')
print('</div>')

# Parse form data
form = cgi.FieldStorage()
if form:
    print('<h2>Form Parameters:</h2>')
    for key in form.keys():
        value = form.getvalue(key)
        print(f'<div class="param"><strong>{key}:</strong> {value}</div>')

print("""

</body>
</html>""")

