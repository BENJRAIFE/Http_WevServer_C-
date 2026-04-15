#!/usr/bin/env python3
import cgi, cgitb
cgitb.enable()

form = cgi.FieldStorage()
print("HTTP/1.0 200 OK\r\n", end="")
print("Content-Type: text/html\n")
print("""<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Login Result - CGI Scripts</title>
    <style>
        @import url('https://fonts.googleapis.com/css2?family=Inter:wght@300;400;500;600;700&display=swap');
        * { margin: 0; padding: 0; box-sizing: border-box; }
        :root {
            --primary-gradient: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            --glass-bg: rgba(255, 255, 255, 0.1);
            --glass-border: rgba(255, 255, 255, 0.2);
            --text-primary: #ffffff;
            --text-secondary: rgba(255, 255, 255, 0.8);
            --dark-gradient: linear-gradient(135deg, #0c0c0c 0%, #1a1a1a 100%);
        }
        body {
            font-family: 'Inter', sans-serif;
            background: var(--dark-gradient);
            min-height: 100vh;
            padding: 2rem;
        }
        .result-container {
            max-width: 800px;
            margin: 0 auto;
            background: var(--glass-bg);
            backdrop-filter: blur(20px);
            border: 1px solid var(--glass-border);
            border-radius: 24px;
            padding: 3rem 2rem;
            box-shadow: 0 20px 60px rgba(0, 0, 0, 0.3);
        }
        .header { text-align: center; margin-bottom: 3rem; }
        .icon { font-size: 4rem; margin-bottom: 1rem; }
        .result-title {
            font-size: 2rem; font-weight: 600; color: var(--text-primary);
            margin-bottom: 1rem;
            background: linear-gradient(135deg, #a855f7, #7c3aed);
            -webkit-background-clip: text;
            -webkit-text-fill-color: transparent;
            background-clip: text;
        }
        .info-section {
            background: rgba(0, 0, 0, 0.3);
            border-radius: 12px;
            padding: 1.5rem;
            margin-bottom: 2rem;
            border: 1px solid rgba(255, 255, 255, 0.1);
        }
        .section-title {
            color: var(--text-primary);
            font-weight: 600;
            margin-bottom: 1rem;
            font-size: 1.2rem;
        }
        .info-item {
            background: rgba(168, 85, 247, 0.1);
            border-left: 3px solid #a855f7;
            padding: 1rem;
            margin-bottom: 0.5rem;
            border-radius: 0 8px 8px 0;
            font-family: 'Monaco', monospace;
            font-size: 0.9rem;
            color: var(--text-primary);
        }
        .error {
            background: rgba(239, 68, 68, 0.1);
            border-left: 3px solid #ef4444;
            padding: 1rem;
            border-radius: 0 8px 8px 0;
            color: #fca5a5;
            text-align: center;
        }
        .back-btn {
            background: var(--primary-gradient);
            color: white;
            border: none;
            padding: 0.75rem 2rem;
            border-radius: 12px;
            font-weight: 600;
            text-decoration: none;
            display: inline-block;
            margin-top: 2rem;
            transition: all 0.3s ease;
        }
        .back-btn:hover {
            transform: translateY(-2px);
            box-shadow: 0 8px 25px rgba(168, 85, 247, 0.3);
        }
    </style>
</head>
<body>
    <div class="result-container">
        <div class="header">
            <div class="icon">🔐</div>
            <h2 class="result-title">Login Result</h2>
        </div>
""")

if "username" in form and "password" in form:
    username = form["username"].value
    password = form["password"].value
    print(f"""
        <div class="info-section">
            <div class="section-title">✅ Login Successful</div>
            <div class="info-item">Username: {username}</div>
            <div class="info-item">Password: {password}</div>
        </div>
    """)
else:
    print("""
        <div class="info-section">
            <div class="section-title">⚠️ No Data</div>
            <div class="error">No form data received. Please try again.</div>
        </div>
    """)

print("""
        <div style="text-align: center;">
            <a href="../CGI/" class="back-btn">← Back to CGI Scripts</a>
        </div>
    </div>
</body>
</html>
""")
