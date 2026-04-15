#! /usr/bin/env python3
import cgi, cgitb
cgitb.enable()

form = cgi.FieldStorage()
print("Content-Type: text/html\n")
print("<html><body>")
if "username" in form and "password" in form:
    print(f"<h2>Welcome {form['username'].value}!</h2>")
    print(f"<p>Your password is {form['password'].value}</p>")
else:
    print("<h2>No form data received</h2>")
print("</body></html>")