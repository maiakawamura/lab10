#! /usr/bin/python3
import cgi, cgitb
import sys
import subprocess
import os
import mmap
import struct

# Create instance of FieldStorage
form = cgi.FieldStorage()

# Get data from fields
adc_freq_hz  = int(form.getvalue('adc_freq_hz'))
tune_freq_hz  = int(form.getvalue('tune_freq_hz'))
streaming = form.getvalue('streaming')

adc_pinc = int(adc_freq_hz*(2**27)/125000000)
tune_pinc = int(tune_freq_hz*(2**27)/125000000)

if streaming == "streaming":
    enable = 0x00000002
else:
    enable = 0x00000000

# set registers:
base_address = 0x43c00000
map_length = 0x1000
fd = os.open("/dev/mem", os.O_RDWR | os.O_SYNC)
mem = mmap.mmap(fd, map_length, mmap.MAP_SHARED, mmap.PROT_READ | mmap.PROT_WRITE, offset=base_address)

reg0 = 0x0
reg1 = 0x4
reg2 = 0x8

mem[reg0 : reg0 + 4] = struct.pack("<L", adc_pinc)
mem[reg1 : reg1 + 4] = struct.pack("<L", tune_pinc)
mem[reg2 : reg2 + 4] = struct.pack("<L", enable)

mem.close()
os.close(fd)

# Send the result to the browser
print ("Content-type:text/html")
print()
print ("<html>")
print ('<head>')
print ("<title>Radio Configurator</title>")
print ('</head>')
print ('<body>')
print ("<h2>Radio Configurator</h2>")
print ("Setting up the radio now...")
print ("ADC Freq = %d, Tune Freq = %d" %(adc_freq_hz,tune_freq_hz))
if (streaming == "streaming"):
    print ("streaming is Enabled<br>")
else :
    print ("streaming is Disabled<br>")
print ('</body>')
print ('</html>')

