import xml.etree.ElementTree as ET
#from lxml import etree as ET
# Import modules for CGI handling
import cgi
# Create instance of FieldStorage
form = cgi.FieldStorage()
# Get data from fields
#rowcount = form.getvalue('rowcount')
#rowid = form.getvalue('rowid')
#rowcount = '3'
rowidd = 4
#r = 'rowid' + rowid
#m = 'mapid' + rowid
tree = ET.parse('protocolconfig.xml')
root = tree.getroot()
for rows in root.findall('rows'):
 	rowid = int(rows.find('rowid').text)
      	if rowid == rowidd:
		root.remove(rows)
	 	
#a = root.find(r)
#root.remove(a)
#b = root.find('m')
#root.remove(b)
#r1 = int(rowcount) - 1
#for elem in root.iter('rowcount'):
#    elem.text = str(r1)
tree.write('protocolconfig.xml', encoding="utf-8")
