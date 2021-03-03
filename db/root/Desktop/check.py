import os

f="456"
l="345"
cmmand = "echo -n " + "\"" + f + "|" + l + "\"" + " >/home/root/Desktop/spam.txt"
print(cmmand)
os.system(cmmand)
#os.system('echo -n \"{f}|{l}\" > /home/root/Desktop/spam.txt');
