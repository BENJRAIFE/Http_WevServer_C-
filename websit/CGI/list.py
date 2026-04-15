import os
import json

# Directory path for /DELETE/POST/
DIRECTORY_PATH = './websit/DELETE/POST'
print("HTTP/1.0 200 OK\r\n", end="")
print("Content-Type: text/html\r\n", end="")

try:
    # Ensure the directory exists
    if not os.path.exists(DIRECTORY_PATH):
        print(f"Content-Length: {2}\r\n", end="")
        print("\r\n", end="")
        print(json.dumps([]))  # Print empty array if directory doesn't exist
        exit()

    # Get list of files in the directory
    files = [f for f in os.listdir(DIRECTORY_PATH) if os.path.isfile(os.path.join(DIRECTORY_PATH, f))]
    
    # Print files as JSON array
    print(f"Content-Length: {len(json.dumps(files))}\r\n", end="")
    print("\r\n", end="")
    print(json.dumps(files))
except Exception as e:
    # Print error as JSON object
    print(json.dumps({'error': str(e)}))