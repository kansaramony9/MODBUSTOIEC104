update on Fri Mar  5 13:18:36 IST 2021

1)File present in /home/root/
	1) checking_cron    2) multi_server          3) sqlite_text
	4) default 5)didata   6) spamconversatio 7)export 8)   sqlite_modbus

######################################################################################### 
2) CRONTAB

*/1 * * * * /home/root/checking_cron
@reboot /home/root/default

##########################################################################################

3) checking_cron.c outfile name checking_cron

	->check all program running or not default_file name for checking (didata,multi_server,sqlite_modbus)
	
	-> this file also responsible for startup program after reboot
###########################################################################################

4) sqlite_text.c outfile name sqlite_text

	->create text file for protocol conifugration in path /www/pages/iec104/data_text/ 

###########################################################################################

5) default is shell script contain;

	/home/root/sqlite_text/
	sleep 2	
	/home/root/export
###############################################################################################

6) export is use to export io in device	

##############################################################################################

7) sqlite_modbus to read modbus device rs485

	responsible for read data and passing to spamconversatio for spam conversation
	create file nt'mapid'.txt if data read succefully its zero(0) if not its one(1)
	store data of modbus in /www/pages/iec_104/data_text/idrowid.txt
#################################################################################################

8) didata 	
	 read digitalinput data and convert to in format of 104
	
		store data into /www/pages/iec_104/data_text/mapid.txt 
		create ntmapid.txt for dataquality good 
#################################################################################################

9) spamconversatio 

	convert modbus data into 104 data (spam conversation)
	store data into /www/pages/iec_104/data_text/mapid.txt 
################################################################################################
10)	multi_server
	iec 104 communication program
	it will not run untill modbus map is done
	coding info
	sponatenous data(change data  according percentage of change given by user )
	periodic data(data will be send according configured period time to upload in database)
	interrogation data()
###############################################################################################
