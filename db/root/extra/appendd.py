from xml.etree import ElementTree
tree = ElementTree.parse("sample.xml")
root =  tree.getroot()
data = ElementTree.Element("data")
data.text = "4"

root.insert(1, data)
tree.write('sample.xml')

