import socket
import hashlib
import struct

HOST = '127.0.0.1'
PORT = 33333
LOGIN = 'user'
PASSWORD = '111111'
SALT = '0000000000000002'
VECTOR = [5.5, 4.5]

sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
sock.connect((HOST, PORT))

md5_hash = hashlib.md5((SALT + PASSWORD).encode('utf-8')).hexdigest().upper()
auth_msg = f"{LOGIN}{SALT}{md5_hash}".encode('utf-8')
sock.sendall(auth_msg)

resp = sock.recv(1024).decode('utf-8').strip()
print(f"Второй клиент: статус аутентификации = {resp}")

if resp == 'OK':
    sock.sendall(struct.pack('<I', 1))
    sock.sendall(struct.pack('<I', len(VECTOR)))
    sock.sendall(struct.pack(f'<{len(VECTOR)}f', *VECTOR))
    
    res_data = sock.recv(4)
    if len(res_data) == 4:
        total = struct.unpack('<f', res_data)[0]
        print(f"Второй клиент: вектор {VECTOR} -> Сумма: {total:.4f}")

sock.close()

