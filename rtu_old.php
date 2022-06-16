<?php
echo 12;
$id = $_GET["id"];
$p0 = $_GET["p0"];
$p1 = $_GET["p1"];
$p2 = $_GET["p2"];
$p3 = $_GET["p3"];
$p4 = $_GET["p4"];
$p5 = $_GET["p5"];
$p6 = $_GET["p6"];
$p7 = $_GET["p7"];
$p8 = $_GET["p8"];
$p9 = $_GET["p9"];
if ($id == 1) {
	$p1 = $p1 / 1000;
	$p2 = $p2 / 1000;
	$p1 = round($p1, 3);
	$p2 = round($p2, 3);
	shell_exec("echo -n '$p1|$p2' >/home/root/railwaydata.txt");
	exec("echo -n 1 >/home/root/dip6.txt");
	exec("echo -n 1 >/home/root/update6.txt");
}

if ($id == 8) // dindayal Port Kandla id=8
{
	$p0 = $p0 / 1000;
	$p1 = $p1 / 1000;
	$p2 = $p2 / 1000;
	$p3 = $p3 / 1000;
	//$p0=$p0;
	//$p1=$p1;
	//$p2=$p2;
	//$p3=$p3;
	//$p0=round($p0,3);
	//$p1=round($p1,3);
	//$p2=round($p2,3);
	//$p3=round($p3,3);

	shell_exec("echo -n '$p2|$p3|$p0|$p1' >/home/root/dpt.txt");
	exec("echo -n 1 >/home/root/dip7.txt");
	exec("echo -n 1 >/home/root/update7.txt");
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=8'&'rtuid=1'&'p0=$p2'&'p1=$p3'&'p2=$p0'&'p3=$p1");
}

//check if request method is POST
if ($_SERVER["REQUEST_METHOD"] == "POST") {
	//Receive Jason Data
	$content = trim(file_get_contents("php://input"));

	//Attempt to decode the incoming RAW post data from JSON.
	$d = json_decode($content, true);

	//If json_decode failed, the JSON is invalid.
	if (!is_array($d)) {
		$error = "Receivd invalid Json error";
		//file_put_contents("log/pds.txt",date("Y/m/d h:i:sa") . $error ."\r\n",FILE_APPEND);
		throw new Exception('Received content contained invalid JSON!');
	}
	$id = $d["deviceid"];
	$para1 = $d["MW-1"];
	$para2 = $d["MVAR-1"];
	$para3 = $d["KWH Import-1"];
	$para4 = $d["KWH Export-1"];
	$para5 = $d["MW-2"];
	$para6 = $d["MVAR-2"];
	$para7 = $d["KWH Import-2"];
	$para8 = $d["KWH Export-2"];
	$para9 = $d["GHI"];
	$para10 = $d["AMB"];

	if ($id == "DR1501DD02") // Assan
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/aasan.txt");
		exec("echo -n 1 > /home/root/dip8.txt");
		exec("echo -n 1 > /home/root/update8.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=7'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para4'&'p3=$para3");
	}
	if ($id == "DR1501DD05") // Ravi Techno                                                                                                                                                               
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		shell_exec("echo -n '$para1|$para2' > /home/root/ravi.txt");
		exec("echo -n 1 > /home/root/dip9.txt");
		exec("echo -n 1 > /home/root/update9.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=4'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=0'&'p3=0");
	}
	if ($id == "4") // Essar                                                                                               
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;
		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		shell_exec("echo -n '$para1|$para2' > /home/root/essar.txt");
		exec("echo -n 1 > /home/root/dip3.txt");
		exec("echo -n 1 > /home/root/update3.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=22'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1501DD06") // Makson Vetified                                                                                                                                                           
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		shell_exec("echo -n '$para1|$para2' > /home/root/makson.txt");
		exec("echo -n 1 > /home/root/dip10.txt");
		exec("echo -n 1 > /home/root/update10.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=5'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=0'&'p3=0");
	}

	if ($id == "DR1501DD07") // Spento Papers                                                                                                                                                             
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		shell_exec("echo -n '$para1|$para2' > /home/root/spento.txt");
		exec("echo -n 1 > /home/root/dip11.txt");
		exec("echo -n 1 > /home/root/update11.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=6'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=0'&'p3=0");
	}

	if ($id == "DR1501DD08") // vareyen solar                                                                                                                                                             
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/vareyn.txt");
		exec("echo -n 1 > /home/root/dip12.txt");
		exec("echo -n 1 > /home/root/update12.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=23'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1501DD10") // sega grenito                                                                                                                                                                    
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/sega.txt");
		exec("echo -n 1 > /home/root/dip13.txt");
		exec("echo -n 1 > /home/root/update13.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=24'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1501DD11") // Abellon Jamnagar                                                                                                                                      
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/abellon.txt");
		exec("echo -n 1 > /home/root/dip14.txt");
		exec("echo -n 1 > /home/root/update14.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=25'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1501DD12") // Icon Granito                                                                                                                                                                 
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/icon.txt");
		exec("echo -n 1 > /home/root/dip16.txt");
		exec("echo -n 1 > /home/root/update16.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=29'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1505RTU01") // taxus                                        
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4|0|0' > /home/root/taxus.txt");
		exec("echo -n 1 > /home/root/dip15.txt");
		exec("echo -n 1 > /home/root/update15.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=30'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1505RTU02") // DPT New                                                                                            
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;
		$para5 = $para5 / 1000;
		$para6 = $para6 / 1000;
		$para7 = $para7 / 1000;
		$para8 = $para8 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		$para5 = round($para5, 4);
		$para6 = round($para6, 4);
		$para7 = round($para7, 4);
		$para8 = round($para8, 4);
		shell_exec("echo -n '$para1|$para2|$para5|$para6' > /home/root/dptnew.txt");
		exec("echo -n 1 > /home/root/dip17.txt");
		exec("echo -n 1 > /home/root/update17.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=8'&'rtuid=2'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=8'&'rtuid=3'&'p0=$para5'&'p1=$para6'&'p2=$para7'&'p3=$para8");
	}
	if ($id == "DR1505RTU04") // Visual 
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;
		$para5 = $para5 / 1000;
		$para6 = $para6 / 1000;
		$para7 = $para7 / 1000;
		$para8 = $para8 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		$para5 = round($para5, 4);
		$para6 = round($para6, 4);
		$para7 = round($para7, 4);
		$para8 = round($para8, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4|$para5|$para6|$para7|$para8|$para9|$para10' > /home/root/visual.txt");
		exec("echo -n 1 > /home/root/dip18.txt");
		exec("echo -n 1 > /home/root/update18.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=32'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=32'&'rtuid=2'&'p0=$para5'&'p1=$para6'&'p2=$para7'&'p3=$para8");
	}
	if ($id == "DR1505RTU05") // Excel                    
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4|$para9|$para10' > /home/root/excell.txt");
		exec("echo -n 	1 > /home/root/dip19.txt");
		exec("echo -n 1 > /home/root/update19.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=33'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1505RTU07") // Rolex              
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/rolex.txt");
		exec("echo -n 1 > /home/root/dip20.txt");
		exec("echo -n 1 > /home/root/update20.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=35'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1505RTU08") // sunrise
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/sunrise.txt");
		exec("echo -n 1 > /home/root/dip23.txt");
		exec("echo -n 1 > /home/root/update23.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=41'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1505RTU15") // Ravikiran
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/ravikiran.txt");
		exec("echo -n 1 > /home/root/dip22.txt");
		exec("echo -n 1 > /home/root/update22.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=40'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1505RTU10") // trivedi                                                                                                                                                                        
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		if ($para3 > 0) {
			shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/trivedi.txt");
			exec("echo -n 1 > /home/root/dip21.txt");
			exec("echo -n 1 > /home/root/update21.txt");
			echo "done";
			shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=39'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
		}
	}
	if ($id == "DR1505RTU11") // Millenium Granito
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/millenium_g.txt");
		exec("echo -n 1 > /home/root/dip24.txt");
		exec("echo -n 1 > /home/root/update24.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=43'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1505RTU17")  // antique
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/antique.txt");
		exec("echo -n 1 > /home/root/dip25.txt");
		exec("echo -n 1 > /home/root/update25.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=38'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1503025")    // Ganeshwani                                                                                                               
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;
		$para5 = $para9;
		$para6 = $para10;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		$para5 = round($para5, 2);
		$para6 = round($para6, 2);
		shell_exec("echo -n '$para1|$para2|$para3|$para4|$para5|$para6' > /home/root/ganeshwani.txt");
		exec("echo -n 1 > /home/root/dip26.txt");
		exec("echo -n 1 > /home/root/update26.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=44'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1505RTU09")    // Edicon
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/edicon.txt");
		exec("echo -n 1 > /home/root/dip27.txt");
		exec("echo -n 1 > /home/root/update27.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=37'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	}
	if ($id == "DR1503031")    // sunkon                                                                                                     
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;
		$para5 = $para5 / 1000;
		$para6 = $para6 / 1000;
		$para7 = $para7 / 1000;
		$para8 = $para8 / 1000;
		$para9 = 0;
		$para10 = 0;

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4|$para5|$para6|$para7|$para8|$para9|$para10' > /home/root/sunkon.txt");
		exec("echo -n 1 > /home/root/dip28.txt");
		exec("echo -n 1 > /home/root/update28.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=45'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=45'&'rtuid=2'&'p0=$para5'&'p1=$para6'&'p2=$para7'&'p3=$para8");
	}
	if ($id == "DR1503027")    // monosteel                                           
	{
		$para1 = $para1 / 1000;
		$para2 = $para2 / 1000;
		$para3 = $para3 / 1000;
		$para4 = $para4 / 1000;
		$para5 = $para5 / 1000;
		$para6 = $para6 / 1000;
		$para7 = $para7 / 1000;
		$para8 = $para8 / 1000;
		$para9 = 0;
		$para10 = 0;
		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		$para3 = round($para3, 4);
		$para4 = round($para4, 4);
		$para5 = round($para5, 4);
		$para6 = round($para6, 4);
		$para7 = round($para7, 4);
		$para8 = round($para8, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4|$para5|$para6|$para7|$para8|$para9|$para10' > /home/root/monosteel.txt");
		exec("echo -n 1 > /home/root/dip29.txt");
		exec("echo -n 1 > /home/root/update29.txt");
		echo "done";
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=46'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
		shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=46'&'rtuid=2'&'p0=$para5'&'p1=$para6'&'p2=$para7'&'p3=$para8");
	}
} else {
	echo "Not a POST Data";
}
