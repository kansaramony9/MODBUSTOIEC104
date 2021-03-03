import subprocess 
id = subprocess.call("ls -l", shell=True)
print("checkall")
print(id)
