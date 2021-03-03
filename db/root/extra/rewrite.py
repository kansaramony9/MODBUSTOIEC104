import xml.etree.ElementTree as ET

tree = ET.parse('items.xml')
root = tree.getroot()

# changing a field text
for elem in root.iter('item'):
    elem.text = 'text'

# modifying an attribute
#for elem in root.iter('item'):
#    elem.set('name', 'tem1')

# adding an attribute
#for elem in root.iter('item'):
#    elem.set('name2', 'newitem3')

tree.write('items.xml')


