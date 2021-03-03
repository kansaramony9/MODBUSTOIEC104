#!/usr/bin/python
import sys
import xml.etree.ElementTree as ET
# Import modules for CGI handling
import cgi
# Create instance of FieldStorage
form = cgi.FieldStorage()
# Get data from fields
#rowcount = form.getvalue('rowcount')
#rowid = form.getvalue('rowid')
#sid = form.getvalue('sid')
#des = form.getvalue('des')
#ftype = form.getvalue('ftype')
#dtype = form.getvalue('dtype')
#sadd = form.getvalue('sadd')
#points = form.getvalue('points')
#llimit = form.getvalue('llimit')
#ulimit = form.getvalue('ulimit')
#print(device_name)
rowcount = '2'
rowid = '2'
rowid = '3'
sid = '2'
des = 'sdfghj'
ftype = '3'
dtype = '1'
sadd = '111'
points = '4'
llimit = '-9999'
ulimit = '9999'
r1 = int(rowid) + 1
r = 'rowid' + str(r1)
print(r)
#r2 = int(rowcount) + 1
tree = ET.parse('protocolconfig.xml')
root = tree.getroot()
b = ET.SubElement(root, r)
c = ET.SubElement(b,'rowid')
c.text = str(r1)
c1 = ET.SubElement(b,'slaveaddress')
c1.text = sid
c2 = ET.SubElement(b,'functiontype')
c2.text = ftype
c3 = ET.SubElement(b,'description')
c3.text = des
c4 = ET.SubElement(b,'dataformat')
c4.text = dtype
c5 = ET.SubElement(b,'startaddress')
c5.text = sadd
c6 = ET.SubElement(b,'points')
c6.text = points
c7 = ET.SubElement(b,'lowerlimit')
c7.text = llimit
c8 = ET.SubElement(b,'upperlimit')
c8.text = ulimit
tree.write('protocolconfig.xml')
#print "Done"
sys.stdout.write('Done')
sys.stdout.flush()
