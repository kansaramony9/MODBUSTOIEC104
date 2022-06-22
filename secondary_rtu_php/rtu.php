<?php

include_once "commonFunctions.php";

//shell_exec("echo `date`': File called. method = ".$_SERVER["REQUEST_METHOD"]." , url = ".$_SERVER[REQUEST_URI]." , request params = ".print_r($d,true)."' >> /www/pages/test.txt");

if ($_SERVER["REQUEST_METHOD"] == "POST") {
	//Receive Json Data                                                                                                                                                                                        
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
	$p1 = $d["MW-1"];
	$p2 = $d["MVAR-1"];
	$p3 = $d["KWH Import-1"];
	$p4 = $d["KWH Export-1"];
	$p5 = $d["MW-2"];
	$p6 = $d["MVAR-2"];
	$p7 = $d["KWH Import-2"];
	$p8 = $d["KWH Export-2"];
	$p9 = $d["GHI"];
	$p10 =  $d["AMB"];


	// shell_exec("echo `date`:'$id,$p1,$p2,$p3,$p4,$p5,$p6,$p7,$p8,$p9,$p10' >> /www/pages/log.txt");
} else {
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
	// shell_exec("echo `date`:'$id,$p1,$p2,$p3,$p4,$p5,$p6,$p7,$p8,$p9' >> /www/pages/log.txt");
}

$locationId = [];
$mapIndex = 1;
$descriptionIndex = 3;
$objAddIndex = 6;
$mapIdIndex = 1;
$urlStr2 = "";
$rtuid2 = "";

/* Analog Mapping */
$mappingDetails = getMappingDetails($id);
// shell_exec("echo `date`:'" . print_r($mappingDetails, true) . "' >> /www/pages/log.txt");
$rowid = count($mappingDetails) > 10 ? $mappingDetails[count($mappingDetails) - 2] : -1; //fetching rowid from array
$mapid = count($mappingDetails) > 10 ? $mappingDetails[$mapIdIndex] : -1; //fetching mapid from array
$objAddr = $mappingDetails[$objAddIndex];

/*Digital Mapping for given client Id */
$digitalMappingDetails = getDigitalInputMappingDetails($id);
$digitalRowId = count($digitalMappingDetails) > 10 ? $digitalMappingDetails[count($digitalMappingDetails) - 2] : -1; //fetching rowid from array
$digitalMapId = count($digitalMappingDetails) > 10 ? $digitalMappingDetails[$mapIdIndex] : -1; //fetching mapid from array
$digitalObjAddr = $digitalMappingDetails[$objAddIndex];


switch ($id) {
	case 8: //dindayal Port Kandla
		shell_exec("echo -n '" . print_r($_GET, true) . "' > dpt.txt");

		$p0 = $p0 / 1000;
		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;

		$dataStr = "$p2,$p3,$p0,$p1";
		$urlStr = "'p0=$p2'&'p1=$p3'&'p2=$p0'&'p3=$p1";
		$ssid = 8;
		$rtuid = 1;

		exec("echo -n 1 >/home/root/dip7.txt");
		exec("echo -n 1 >/home/root/update7.txt");
		echo "done";
		break;

	case "DR1501DD02": //Assan
		shell_exec("echo -n '" . print_r($d, true) . "' > aasan.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);

		$dataStr = "$p1,$p2,$p3,$p4";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 7;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip8.txt");
		exec("echo -n 1 > /home/root/update8.txt");
		echo "done";
		break;

	case "DR1501DD05": //Ravi Techno    
		shell_exec("echo -n '" . print_r($d, true) . "' > ravi.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);

		$dataStr = "$p1,$p2";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0";
		$ssid = 4;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip9.txt");
		exec("echo -n 1 > /home/root/update9.txt");
		echo "\ndone";
		break;
	case "4": //Essar
		shell_exec("echo -n '" . print_r($d, true) . "' > essar.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);

		$dataStr = "$p1,$p2";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0";
		$ssid = 22;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip3.txt");
		exec("echo -n 1 > /home/root/update3.txt");
		echo "done";
		break;

	case "DR1501DD06": //Makson Vetified
		shell_exec("echo -n '" . print_r($d, true) . "' > makson.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);


		$dataStr = "$p1,$p2";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0";
		$ssid = 5;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip10.txt");
		exec("echo -n 1 > /home/root/update10.txt");
		echo "done";
		break;
	case "DR1501DD07": // Spento Papers 
		shell_exec("echo -n '" . print_r($d, true) . "' > spento.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);

		$dataStr = "$p1,$p2";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0";
		$ssid = 6;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip11.txt");
		exec("echo -n 1 > /home/root/update11.txt");
		echo "done";

		break;
	case "DR1501DD08": //vareyen solar      
		shell_exec("echo -n '" . print_r($d, true) . "' > vareyn.txt");


		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);

		$dataStr = "$p1,$p2,$p3,$p4";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 23;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip12.txt");
		exec("echo -n 1 > /home/root/update12.txt");
		echo "done";
		break;
	case "DR1501DD10": //sega grenito   
		shell_exec("echo -n '" . print_r($d, true) . "' > sega.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);

		$dataStr = "$p1,$p2";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 24;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip13.txt");
		exec("echo -n 1 > /home/root/update13.txt");
		echo "done";
		break;
	case "DR1501DD11": //Abellon Jamnagar
		shell_exec("echo -n '" . print_r($d, true) . "' > abellon.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);

		$dataStr = "$p1,$p2,$p3,$p4";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 25;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip14.txt");
		exec("echo -n 1 > /home/root/update14.txt");
		echo "done";
		break;
	case "DR1501DD12": //Icon Granito    

		shell_exec("echo -n '" . print_r($d, true) . "' > icon.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);

		$dataStr = "$p1,$p2";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 29;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip16.txt");
		exec("echo -n 1 > /home/root/update16.txt");
		echo "done";
		break;
	case "DR1505RTU01": //taxus    

		shell_exec("echo -n '" . print_r($d, true) . "' > taxus.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);

		$dataStr = "$p1,$p2,$p3,$p4,0,0";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 30;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip15.txt");
		exec("echo -n 1 > /home/root/update15.txt");
		echo "done";
		break;
	case "DR1505RTU02": //DPT New    

		shell_exec("echo -n '" . print_r($d, true) . "' > dptnew.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;
		$p5 = $p5 / 1000;
		$p6 = $p6 / 1000;
		$p7 = $p7 / 1000;
		$p8 = $p8 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);
		$p5 = round($p5, 4);
		$p6 = round($p6, 4);
		$p7 = round($p7, 4);
		$p8 = round($p8, 4);

		$dataStr = "$p1,$p2,$p5,$p6";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 8;
		$rtuid = 2;
		$urlStr2 = "'p0=$p5'&'p1=$p6'&'p2=$p7'&'p3=$p8";
		$rtuid2 = 3;

		exec("echo -n 1 > /home/root/dip17.txt");
		exec("echo -n 1 > /home/root/update17.txt");
		echo "done";
		break;
	case "DR1505RTU04": //Visual    

		shell_exec("echo -n '" . print_r($d, true) . "' > visual.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;
		$p5 = $p5 / 1000;
		$p6 = $p6 / 1000;
		$p7 = $p7 / 1000;
		$p8 = $p8 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);
		$p5 = round($p5, 4);
		$p6 = round($p6, 4);
		$p7 = round($p7, 4);
		$p8 = round($p8, 4);

		$dataStr = "$p1,$p2,$p3,$p4,$p5,$p6,$p7,$p8,$p9,$p10";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 32;
		$rtuid = 1;
		$urlStr2 = "'p0=$p5'&'p1=$p6'&'p2=$p7'&'p3=$p8";
		$rtuid2 = 2;

		exec("echo -n 1 > /home/root/dip18.txt");
		exec("echo -n 1 > /home/root/update18.txt");
		echo "done";
		break;

	case "DR1505RTU05": //excel    

		shell_exec("echo -n '" . print_r($d, true) . "' > excel.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);

		$dataStr = "$p1,$p2,$p3,$p4";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 33;
		$rtuid = 1;

		exec("echo -n 	1 > /home/root/dip19.txt");
		exec("echo -n 1 > /home/root/update19.txt");
		echo "done";
		break;
	case "DR1505RTU07": //Rolex    

		shell_exec("echo -n '" . print_r($d, true) . "' > rolex.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);

		$dataStr = "$p1,$p2,$p3,$p4";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 35;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip20.txt");
		exec("echo -n 1 > /home/root/update20.txt");
		echo "done";
		break;
	case "DR1505RTU08": //sunrise    

		shell_exec("echo -n '" . print_r($d, true) . "' > sunrise.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);

		$dataStr = "$p1,$p2";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 41;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip23.txt");
		exec("echo -n 1 > /home/root/update23.txt");
		echo "done";
		break;
	case "DR1505RTU15": //Ravikiran    

		shell_exec("echo -n '" . print_r($d, true) . "' > ravikiran.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);

		$dataStr = "$p1,$p2,$p3,$p4";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 40;
		$rtuid = 1;

		exec("echo -n 1 > /home/root/dip22.txt");
		exec("echo -n 1 > /home/root/update22.txt");
		echo "done";
		break;

	case "DR1505RTU10": //trivedi    

		shell_exec("echo -n '" . print_r($d, true) . "' > trivedi.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);

		if ($p3 < 0) {
			echo "Trivedi parameter 3 $p3 is less than 0.";
			exit;
		}
		$dataStr = "$p1,$p2,$p3,$p4";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 39;
		$rtuid = 1;


		exec("echo -n 1 > /home/root/dip21.txt");
		exec("echo -n 1 > /home/root/update21.txt");
		echo "done";
		break;
	case "DR1505RTU11": // Millenium Granito

		shell_exec("echo -n '" . print_r($d, true) . "' > millenium_granito.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);


		$dataStr = "$p1,$p2,$p3,$p4";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 43;
		$rtuid = 1;


		exec("echo -n 1 > /home/root/dip24.txt");
		exec("echo -n 1 > /home/root/update24.txt");
		echo "done";
		break;

	case "DR1505RTU17": // antique

		shell_exec("echo -n '" . print_r($d, true) . "' > antique.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);


		$dataStr = "$p1,$p2,$p3,$p4";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 38;
		$rtuid = 1;


		exec("echo -n 1 > /home/root/dip25.txt");
		exec("echo -n 1 > /home/root/update25.txt");
		echo "done";
		break;
	case "DR1503025": // Ganeshwani

		shell_exec("echo -n '" . print_r($d, true) . "' > ganeshwani.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;
		$p5 = $p9;
		$p6 = $p10;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);
		$p5 = round($p5, 2);
		$p6 = round($p6, 2);


		$dataStr = "$p1,$p2,$p3,$p4,$p5,$p6";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 44;
		$rtuid = 1;


		exec("echo -n 1 > /home/root/dip26.txt");
		exec("echo -n 1 > /home/root/update26.txt");
		echo "done";
		break;
	case "DR1505RTU09": // Edicon

		shell_exec("echo -n '" . print_r($d, true) . "' > edicon.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);


		$dataStr = "$p1,$p2";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 37;
		$rtuid = 1;


		exec("echo -n 1 > /home/root/dip27.txt");
		exec("echo -n 1 > /home/root/update27.txt");
		echo "done";
		break;

	case "DR1503031": // sunkon

		shell_exec("echo -n '" . print_r($d, true) . "' > sunkon.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;
		$p5 = $p5 / 1000;
		$p6 = $p6 / 1000;
		$p7 = $p7 / 1000;
		$p8 = $p8 / 1000;
		$p9 = 0;
		$p10 = 0;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);


		$dataStr = "$p1,$p2,$p3,$p4,$p5,$p6,$p7,$p8,$p9,$p10";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 45;
		$rtuid = 1;
		$urlStr2 = "'p0=$p5'&'p1=$p6'&'p2=$p7'&'p3=$p8";
		$rtuid2 = 2;

		exec("echo -n 1 > /home/root/dip28.txt");
		exec("echo -n 1 > /home/root/update28.txt");
		echo "done";
		break;
	case "DR1503027": // monosteel

		shell_exec("echo -n '" . print_r($d, true) . "' > monosteel.txt");

		$p1 = $p1 / 1000;
		$p2 = $p2 / 1000;
		$p3 = $p3 / 1000;
		$p4 = $p4 / 1000;
		$p5 = $p5 / 1000;
		$p6 = $p6 / 1000;
		$p7 = $p7 / 1000;
		$p8 = $p8 / 1000;
		$p9 = 0;
		$p10 = 0;

		$p1 = round($p1, 4);
		$p2 = round($p2, 4);
		$p3 = round($p3, 4);
		$p4 = round($p4, 4);
		$p5 = round($p5, 4);
		$p6 = round($p6, 4);
		$p7 = round($p7, 4);
		$p8 = round($p8, 4);

		$dataStr = "$p1,$p2,$p3,$p4,$p5,$p6,$p7,$p8,$p9,$p10";
		$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
		$ssid = 46;
		$rtuid = 1;
		$urlStr2 = "'p0=$p5'&'p1=$p6'&'p2=$p7'&'p3=$p8";
		$rtuid2 = 2;

		exec("echo -n 1 > /home/root/dip29.txt");
		exec("echo -n 1 > /home/root/update29.txt");
		echo "done";
		break;
	default:
		$description = "";
		$datastr = "0";
		$urlStr = "'p0=0'&'p1=0'&'p2=0'&'p3=0";
		$ssid = -1;
		$rtuid = -1;
		echo "done";
		exit;
		break;
}

/* sending data to leenode server */
//shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=$ssid'&'rtuid=$rtuid'&$urlStr");

//for sending data for 2nd rtu id for same ss if present
if (strlen($urlStr2) > 1) {
	//shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=$ssid'&'rtuid=$rtuid2'&$urlStr2");
}

/* Updating Analog modbus data and nt flag of iec104 for given client id*/
shell_exec("echo -n '$dataStr' > /www/pages/iec104/data_text/id" . $rowid . ".txt"); //
shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt" . $mapid . ".txt");

/* Updating Digital modbus data and nt flag of iec104 for given client id*/
shell_exec("echo -n '1' > /www/pages/iec104/data_text/id" . $digitalRowId . ".txt");
shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt" . $digitalMapId . ".txt");
