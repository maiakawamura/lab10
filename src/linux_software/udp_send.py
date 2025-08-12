import socket
import sys

# get commandline args
n = len(sys.argv)
UDP_IP = sys.argv[1]
NPACKETS = int(sys.argv[2])

UDP_PORT = 25344

print("Sending 10 UDP packets ...\n")

# data to send
MESSAGE = bytearray([1]*1028)

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

# send message NPACKETS times
for i in range(NPACKETS):
	sock.sendto(MESSAGE, (UDP_IP, UDP_PORT))

print("Finished sending!\n")

sock.close()
