#!/usr/bin/python
import tarfile
import sys , os

def reset(tarinfo):
    tarinfo.uid = tarinfo.gid = 0
    tarinfo.uname = tarinfo.gname = "root"
    return tarinfo
tar = tarfile.open("/www/pages/iec104/my_folder/model.tar.gz", "w:gz")
tar.add("/www/pages/iec104/model", arcname="model")
#tar.add("/www/pages/iec104/model")
tar.close()
#print "Done"
#execfile('/home/root/exportt.py')
sys.stdout.write('Done')
sys.stdout.flush()