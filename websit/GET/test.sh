#!/bin/bash
# Simple CGI Script in Bash
# Save as: test.cgi
# Make executable: chmod +x test.cgi

echo "Content-Type: text/html"
echo ""
echo "<!DOCTYPE html>"
echo "<html>"
echo "<head><title>CGI Test Script</title></head>"
echo "<body>"
echo "<h1>CGI Script Working!</h1>"
echo "<p>Server: $(hostname)</p>"
echo "<p>Date: $(date)</p>"
echo "<p>Current User: $(whoami)</p>"
echo "<p>Working Directory: $(pwd)</p>"

# Display environment variables
echo "<h2>Environment Variables:</h2>"
echo "<ul>"
echo "<li>REQUEST_METHOD: $REQUEST_METHOD</li>"
echo "<li>QUERY_STRING: $QUERY_STRING</li>"
echo "<li>CONTENT_TYPE: $CONTENT_TYPE</li>"
echo "<li>HTTP_USER_AGENT: $HTTP_USER_AGENT</li>"
echo "<li>REMOTE_ADDR: $REMOTE_ADDR</li>"
echo "</ul>"

# Parse query string if GET request
if [ "$REQUEST_METHOD" = "GET" ] && [ -n "$QUERY_STRING" ]; then
    echo "<h2>Query Parameters:</h2>"
    echo "<ul>"
    IFS='&' read -ra PARAMS <<< "$QUERY_STRING"
    for param in "${PARAMS[@]}"; do
        echo "<li>$param</li>"
    done
    echo "</ul>"
fi

echo "</body>"
echo "</html>"

