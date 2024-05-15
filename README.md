# Customer Detail

DAHOD Railway

# MODBUSTOIEC104

Modbus to IEC104 Converter with 8 Digital Input (on board), 2 Analog Input (on board) and external program for including any number of Digital Card of 16 DI each.

- Created from bit_masking_di_card changed program multi_server_shm.c
- They had requirement for getting periodic data at configured interval at every 15 minute, for example if current time is 12 hr and 39 minute then next data should be received 12:45 and thereafter at 13:00,13:15,13:30 and so on.
- But in our case we consider this interval from the time at which it is connected to IEC104 slave, for example if current time is 12 hr and 39 minute then if configured interval is 15 minute then is will send periodic data at 12:44 and thereafter at 12:59,13:14,13:29.
- So we have implemented solution where when master connect to slave (in connectionRequestHandler) we are calculating difference in seconds from the next interval when the data is supposed to be sent from slave and we are passing that difference to 'alarm()' which calls the registered periodic handler in signal(SIGALRM, sigalarm_handler). This will work successfully for time interval 2,3,4,5,6,10,12,15,20 and 30 in minute.
- Sending COT spontaneous in periodic function instead of periodic COT at configured interval.

# Set below values before saving/updating for DI Card</b>

- Function Type :- 03 "Read Holding Register"
- Data Format :- "Unsigned Int16"
- Start Address :- I2C card address in decimal. For e.g. starting from 20 "21"
- No. of Points :- 1
- Select :- "DI Card"

# You can check DI Card using below command

$ i2cget -y 1 0x21 0
where 0x21 is DI card number and 0 is for reading DI1-DI8
$ i2cget -y 1 0x21 1
where 0x21 is DI card number and 1 is for reading DI9-DI16

IEC104 Software

=>Language & Software Used:-
a. PHP-CGI :- Works as a back-end
b. Javascript:- for ajax calling to backend PHP server
c. AdminLTE Theme was used for IEC104 software
d. SQLITE 3 as database

=>Setting up project :-

1. The project folder "iec104" must be placed inside "/www/pages/"
2. Create index.html inside "/www/pages/" directory with below code to redirect directly to project

=> Run below command to create iec104 sqlite database:-
$ cd /www/pages/iec104 && sqlite3 db/iec104 '.read db/schema.sql'

============================
"

<html><body>
<script>

location.replace("iec104/index.php")

</script>
</body></html>
"
============================

3. Make sure "devicesummary.xml" and "db" directory(database folder having iec104 database) must be present at path /www/pages/iec104/
4. .out file must be kept inside "/home/root/" and .txt files(text files contains data for mapped device as well as modbus device) must be placed inside "/www/pages/iec104/data_text/"

=>Database:-
Default path:- /www/pages/iec104/db

->Setting up database :-

1. Database File named "iec104" must be present inside db
2. "db" and "db/iec104" must have permission "0777" otherwise software won't be able to perform write operation with database.
3. Check inside "www/pages/iec104/controller/db_connection.php" file if you want to change path and also about permission.

### Device Settings

=>Export Settings:-
Fixed path :- /www/pages/iec104/export_settings
a. It is found inside System->Device Management on website.
b. It is used for exporting iec104 settings which contains (i) db (database directory) (ii) devicesummary.xml
c. A compressed zip file named "export_settings.tar.gz" will be created at "/www/pages/iec104/export_settings"

=>Import Settings:-
Fixed path :- /www/pages/iec104/import_settings
a. It is used for importing settings from external device and expects archive file with extension "tar.gz".The imported archive file will be found at above path.
b. It will overwrite existing db and devicesummary.xml with new imported settings.
c. After importing, check user permissions for "db","db/iec104" set to be "0777".

=>Load Factory Settings:-
Fixed path :- /www/pages/back_up/iec104_backup.tar.gz
a. It will reset entire software with default settings including pages,database,directory. Make sure you had backup before loading factory settings.
b. The path and file name must be exact as stated above otherwise setting won't reset.

=>Update Firmware :-
Fixed path :- /www/pages/iec104/my_upload/
a. Here, existing software will be overwritten with new one.  
b. Folling types of files can be used to update firmware
(i) Archive file(.tar.gz) :- It is used incase of updating entire device.The archive file of new firmware version will be uploaded at above given path and archive file must have two folder "pages" and "root".
(ii)PHP file (.php) :- The software itself searches for uploaded (.php) file inside "/www/pages/iec104" , replaces if found else will be created at "/www/pages/iec104"
(iii)text file (.txt) :- This file contains data that is read by device and will be uploaded inside "/www/pages/iec104/data_text"
(iv)out file :- It will uploaded inside "/home/root" path.
->Steps for generating updated firmware archive file:- 1. Create a folder for instance name it "upload". 2. Inside that create two folder/directory :-
(i)"upload/pages":- Must contain project folder((ex. iec104),back_up folder(ex. iec104_backup.tar.gz) and index.html file.
(ii)"upload/root":- Contains .out file and other data files

=> Coding Structure:-
Here, MVC(Model-View-Controller) concept is used.
->Model:-
a. model folder is created at "/www/pages/iec104/model"
b. It interacts with the database performing sql operations. It has no inforation about who is calling

->View:-
a. Here view all html codes(inside php) are placed.

->Controller:-
a. It acts as middleware between View and model. Path is "/www/pages/iec104/controller". Each controller are created consisting of page

->assets:-
a.assets folder can be found in the project directory "/www/pages/iec104/assets that consists of custom css/javascript apart from AdminLTE template as following
(i) css :- It has two seperate directory for css i.e. "assets/css" consisting of core.css file containig all css properties used inside project.
(ii) javascript :- It is at path "assets/js" and different js is created for different page which contains ajax calls to back-end controller,validation,etc.

->Layouts:- layout folder is present at "/www/pages/iec104/" path consisting divided components of "AdminLTE" template that are used in all pages which are as below:-
a. header :- header.php contains details about page header, required javascript/css links and sign out information
b. sidebar :- sidebar.php has a side panel consisting of all pages list and their redirected links.
c. footer :- footer.php contains view about the company logo and rights.

->functions.php :- most common functions like CRC16 are defined inside this page.
