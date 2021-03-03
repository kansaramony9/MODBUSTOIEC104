import xml.etree.ElementTree as ET
#from lxml import etree as ET
# Import modules for CGI handling
import cgi
# Create instance of FieldStorage
#form = cgi.FieldStorage()
# Get data from fields
#rowids = form.getvalue('rowid')
#sid = form.getvalue('sid')
#des = form.getvalue('des')
#ftype = form.getvalue('ftype')
#dtype = form.getvalue('dtype')
#sadd = form.getvalue('sadd')
#points = form.getvalue('points')
#llimit = form.getvalue('llimit')
#ulimit = form.getvalue('ulimit')
rowids = "2"                      
sid = '2'                        
des = 'sdfghj'                   
ftype = '3'                      
dtype = '1'                      
sadd = '111'                     
points = '4'                     
llimit = '-9999'                 
ulimit = '9999' 
rowidd = int(rowids)
#r = 'rowid' + rowid
#m = 'mapid' + rowid
#rowidss = int(rowids)
#print(rowid)
tree = ET.parse('protocolconfig.xml')
root = tree.getroot()
for rows in root.findall('rows'):
 	rowid = int(rows.find('rowid').text)
	print(rowid)
	if rowid == rowidd:
 		slaveaddress = (rows.find('slaveaddress').text)
 		functiontype = (rows.find('functiontype').text)
 		description = (rows.find('description').text)
 		dataformat = (rows.find('dataformat').text)
 		startadd = (rows.find('startaddress').text)
 		points = (rows.find('points').text)
 		lowerlimit = (rows.find('lowerlimit').text)
 		upperlimit = (rows.find('upperlimit').text)
		rows.text = llimit
		rows.text = llimit
		print( rowid, slaveaddress, functiontype, description, dataformat, startadd, points, lowerlimit, upperlimit)
		#root.remove(rows)
	 	
#a = root.find(r)
#root.remove(a)
#b = root.find('m')
#root.remove(b)
#r1 = int(rowcount) - 1
#for elem in root.iter('rowcount'):
#    elem.text = str(r1)
tree.write('protocolconfig.xml', encoding="utf-8")
