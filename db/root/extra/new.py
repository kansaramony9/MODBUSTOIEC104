import xml.etree.ElementTree as ET
from xml.dom import minidom
#from lxml import etree as ET
tree = ET.parse('protocolconfig.xml')
root = tree.getroot()

a = root.find('rowid3')

b = ET.SubElement(root, 'rowid3')
c = ET.SubElement(b, 'rowid')
c.text = '3'
c1 = ET.SubElement(b,'slaveaddress')
c1.text = '1'
c2 = ET.SubElement(b, 'des')
c2.text = 'asdf'
#child = ET.Element("rowid4")
#root.append(child)
roughed_string = ET.tostring(root)
reprased = minidom.parseString(roughed_string)
print reprased.toprettyxml(indent=" ")
#print prettify
#b = root.getchildren()
#root.remove(a)
tree.write('protocolconfig.xml', encoding="utf-8", indent=" ")
