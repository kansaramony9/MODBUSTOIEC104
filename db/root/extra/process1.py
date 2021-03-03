from subprocess import PIPE, CalledProcessError, check_call, Popen
import os
import subprocess
import sys
program_name = "route"
add = "add"
net = "-net"
ip = "192.168.10.11"
netmask = "netmask"
subnet = "255.255.255.0"
gw = "gw"
gwip = "172.16.16.1"
metric = "metric"
one = "1"
eth = "eth0"
arguments = [ add, net, ip, netmask, subnet, gw, gwip, metric, one, eth]
command = [program_name]
command.extend(arguments)
with open("log.txt", "w") as f:
    try:
        cmd = 'route'
	#check_call([cmd,"-l"], stderr=f)
#(child_stdin, child_stdout, child_stderr) = os.popen3("cmd", mode, bufsize)
	df = Popen(command, stdin=PIPE, stdout=PIPE, stderr=PIPE)
	#cc = df.stderr
	#print(cc)
	#df1 = Popen(["grep", "proces.py"],stdin=df.stdout,stdout=PIPE,stderr=PIPE)
	#df.stdout.close()
	out = df.communicate()
	print(out)
	#cc = df1.communicate()
	#print(cc)
	#output, err = df.communicate()
    except CalledProcessError as e:
        #print(e)
        exit(1)