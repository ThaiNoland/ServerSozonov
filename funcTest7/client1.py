import socket
import hashlib

HOST = '127.0.0.1'
PORT = 33333
LOGIN = 'user'
PASSWORD = '111111'
SALT = '0000000000000001'

sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
sock.connect((HOST, PORT))

md5_hash = hashlib.md5((SALT + PASSWORD).encode('utf-8')).hexdigest().upper()
auth_msg = f"{LOGIN}{SALT}{md5_hash}".encode('utf-8')
sock.sendall(auth_msg)

resp = sock.recv(1024).decode('utf-8').strip()
print(f"Первый клиент: статус аутентификации = {resp}")

if resp == 'OK':
    print("Первый клиент: имитация аварийного обрыва связи...")
    sock.close()

