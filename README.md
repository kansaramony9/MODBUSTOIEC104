# MODBUSTOIEC104

## Commands to setup Modbus-IEC104 UI in portalink Device

1.  apt-get install lighttpd
2.  apt-get install php php-cgi
3.  apt install php php-cgi
4.  apt install php
5.  apt install php7.4
6.  sudo apt update
7.  systemctl start lighttpd
8.  systemctl enable lighttpd
9.  systemctl status lighttpd
10. apt install php
11. apt install php-cgi
12. sudo lighty-enable-mod fastcgi
13. sudo lighty-enable-mod fastcgi-php
14. chmod 777 /var/www/html/iec104/db/
15. chmod 777 /var/www/html/iec104/db/\*
16. apt install sqlite3
17. apt install php-xml
18. systemctl restart lighttpd

Modbus to IEC104 Converter

IEC104 Software

=>Language & Software Used:-
a. PHP-CGI :- Works as a back-end
b. Javascript:- for ajax calling to backend PHP server
c. AdminLTE Theme was used for IEC104 software
d. SQLITE 3 as database

=>Setting up project :-

1. The project folder "iec104" must be placed inside "/var/www/html/"
2. Create index.html inside "/var/www/html/" directory with below code to redirect directly to project

=> Run below command to create iec104 sqlite database:-
$ cd /var/www/html/iec104 && sqlite3 db/iec104 '.read db/schema.sql'

============================
"

<html><body>
<script>

location.replace("iec104/index.php")

</script>
</body></html>
"
============================

3. Make sure "devicesummary.xml" and "db" directory(database folder having iec104 database) must be present at path /var/www/html/iec104/
4. .out file must be kept inside "/home/root/" and .txt files(text files contains data for mapped device as well as modbus device) must be placed inside "/var/www/html/iec104/data_text/"

=>Database:-
Default path:- /var/www/html/iec104/db

->Setting up database :-

1. Database File named "iec104" must be present inside db
2. "db" and "db/iec104" must have permission "0777" otherwise software won't be able to perform write operation with database.
3. Check inside "www/pages/iec104/controller/db_connection.php" file if you want to change path and also about permission.

### Device Settings

=>Export Settings:-
Fixed path :- /var/www/html/iec104/export_settings
a. It is found inside System->Device Management on website.
b. It is used for exporting iec104 settings which contains (i) db (database directory) (ii) devicesummary.xml
c. A compressed zip file named "export_settings.tar.gz" will be created at "/var/www/html/iec104/export_settings"

=>Import Settings:-
Fixed path :- /var/www/html/iec104/import_settings
a. It is used for importing settings from external device and expects archive file with extension "tar.gz".The imported archive file will be found at above path.
b. It will overwrite existing db and devicesummary.xml with new imported settings.
c. After importing, check user permissions for "db","db/iec104" set to be "0777".

=>Load Factory Settings:-
Fixed path :- /var/www/html/back_up/iec104_backup.tar.gz
a. It will reset entire software with default settings including pages,database,directory. Make sure you had backup before loading factory settings.
b. The path and file name must be exact as stated above otherwise setting won't reset.

=>Update Firmware :-
Fixed path :- /var/www/html/iec104/my_upload/
a. Here, existing software will be overwritten with new one.  
b. Folling types of files can be used to update firmware
(i) Archive file(.tar.gz) :- It is used incase of updating entire device.The archive file of new firmware version will be uploaded at above given path and archive file must have two folder "pages" and "root".
(ii)PHP file (.php) :- The software itself searches for uploaded (.php) file inside "/var/www/html/iec104" , replaces if found else will be created at "/var/www/html/iec104"
(iii)text file (.txt) :- This file contains data that is read by device and will be uploaded inside "/var/www/html/iec104/data_text"
(iv)out file :- It will uploaded inside "/home/root" path.
->Steps for generating updated firmware archive file:- 1. Create a folder for instance name it "upload". 2. Inside that create two folder/directory :-
(i)"upload/pages":- Must contain project folder((ex. iec104),back_up folder(ex. iec104_backup.tar.gz) and index.html file.
(ii)"upload/root":- Contains .out file and other data files

=> Coding Structure:-
Here, MVC(Model-View-Controller) concept is used.
->Model:-
a. model folder is created at "/var/www/html/iec104/model"
b. It interacts with the database performing sql operations. It has no inforation about who is calling

->View:-
a. Here view all html codes(inside php) are placed.

->Controller:-
a. It acts as middleware between View and model. Path is "/var/www/html/iec104/controller". Each controller are created consisting of page

->assets:-
a.assets folder can be found in the project directory "/var/www/html/iec104/assets that consists of custom css/javascript apart from AdminLTE template as following
(i) css :- It has two seperate directory for css i.e. "assets/css" consisting of core.css file containig all css properties used inside project.
(ii) javascript :- It is at path "assets/js" and different js is created for different page which contains ajax calls to back-end controller,validation,etc.

->Layouts:- layout folder is present at "/var/www/html/iec104/" path consisting divided components of "AdminLTE" template that are used in all pages which are as below:-
a. header :- header.php contains details about page header, required javascript/css links and sign out information
b. sidebar :- sidebar.php has a side panel consisting of all pages list and their redirected links.
c. footer :- footer.php contains view about the company logo and rights.

->functions.php :- most common functions like CRC16 are defined inside this page.
