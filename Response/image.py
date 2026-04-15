import socket

host = 'localhost'
port = 8080
image_path='Pictures/logo.jpg'
chunck_size=1024


request = (
    "POST /upload HTTP/1.1\r\n"
    "Host: localhost\r\n"
    "Transfer-Encoding: chunked\r\n"
    "Content-Type: image/jpeg\r\n"
    "\r\n"
)

with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
    s.connect((host, port))
    s.sendall(request.encode())
    with open('Pictures/logo.jpg','rb') as f:
        while True:
            chunck=f.read(chunck_size)
            if not chunck:
                break
            s.sendall(f"{len(chunck):X}\r\n".encode())
            s.sendall(chunck)
            s.sendall(b"\r\n")
        s.sendall(b"0\r\n\r\n")
    response = s.recv(4096)
    print(response.decode())



