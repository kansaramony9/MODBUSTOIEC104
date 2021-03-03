import subprocess  
   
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
print(command)
output = subprocess.Popen(command, stdout=subprocess.PIPE).communicate()[0]  
#print output  

