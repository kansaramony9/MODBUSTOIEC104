<?php

/* Primary Server sending data to Secondary Server to keep data sync */


if ($_SERVER["REQUEST_METHOD"] == "GET")                                                                                                                                                                   
{
	$uri = str_replace("&","'&'",$_SERVER[REQUEST_URI]);
	shell_exec("curl -m 10 http://172.16.17.55:81".$uri);
	//shell_exec("echo `date`':curl -m 10 http://172.16.17.55:81".$uri."' > /www/pages/get.txt");
		
}else{
	$content = trim(file_get_contents("php://input"));                                                                                                                                                      
                                                                                                                                                                                                            
    	//Attempt to decode the incoming RAW post data from JSON.                                                                                                                                               
	$d = json_decode($content, true);

	shell_exec("curl -X POST -H \"Content-Type: application/json\" -d '".json_encode($d)."' http://172.16.17.55:81/rtu.php");
	//shell_exec("echo `date`':curl -X POST -H \"Content-Type: application/json\" -d \'".json_encode($d)."\' http://172.16.17.55:81/rtu.php' > /www/pages/post.txt");


}
/* Sending finished */

//shell_exec("echo `date`': File called. method = ".$_SERVER["REQUEST_METHOD"]." , url = ".$_SERVER[REQUEST_URI]." , request params = ".print_r($_REQUEST,true)."' >> /www/pages/test.txt");

if ($_SERVER["REQUEST_METHOD"] == "POST")                                                                                                                                                                   
{                                                                                                                                                                                                           
	//Receive Jason Data                                                                                                                                                                                        
    $content = trim(file_get_contents("php://input"));                                                                                                                                                      
                                                                                                                                                                                                            
    //Attempt to decode the incoming RAW post data from JSON.                                                                                                                                               
    $d = json_decode($content, true);                                                                                                                                                                       
                                                                                                                                                                                                            
    //If json_decode failed, the JSON is invalid.                                                                                                                                                           
    if(!is_array($d))                                                                                                                                                                                       
    {                                                                                                                                                                                                       
		$error = "Receivd invalid Json error";                                                                                                                                                                      
       //file_put_contents("log/pds.txt",date("Y/m/d h:i:sa") . $error ."\r\n",FILE_APPEND);                                                                                                                
        throw new Exception('Received content contained invalid JSON!');                                                                                                                                    
                                                                                                                                                                                                            
    }                                                                                                                                                                                                       
	$id = $d["deviceid"];                                                                                                                                                                                       
	$p1 = $d["MW-1"];                                                                                                                                                                                        
	$p2 = $d["MVAR-1"];                                                                                                                                                                                      
	$p3 = $d["KWH Import-1"];                                                                                                                                                                                
	$p4 = $d["KWH Export-1"];                                                                                                                                                                                
	$p5 = $d["GHI"];                                                                                                                      
	$p6 = $d["AMB"];
	$p7 = $d["rty-2"];//vijapura                                                                                                                      
	$p8 = $d["WHI-2"];//vijapura
	$p9 = $d["MW-2"];                                                                                                                                                                                        
	$p10 = $d["MVAR-2"];                                                                                                                                                                                      
	$p11 = $d["KWH Import-2"];                                                                                                                                                                                
	$p12 = $d["KWH Export-2"];  

  shell_exec("echo `date`:'$id,$p1,$p2,$p3,$p4,$p5,$p6,$p7,$p8,$p9,$p10,$p11,$p12' >> /www/pages/log.txt");

	
	
}else{
	$id = $_GET["id"];
	$p1 = $_GET["mw"];                                                               
	$p2 = $_GET["mvar"];                                                               
	$p3 = $_GET["p3"];                                                               
	$p4 = $_GET["p4"];
	$p5 = $_GET["temp"];
	$p6 = $_GET["ghi"];
	shell_exec("echo `date`:'$id,$p1,$p2,$p3,$p4,$p5,$p6' >> /www/pages/log.txt");
}

$locationId = [];
$mapIndex = 1;
$descriptionIndex = 3;
$objAddIndex = 6;
$mapIdIndex = 1;

$mappingDetails = getMappingDetails($id);
shell_exec("echo `date`:'".print_r($mappingDetails,true)."' >> /www/pages/log.txt");
$rowid = count($mappingDetails) > 10 ? $mappingDetails[count($mappingDetails) - 2] : -1; //fetching rowid from array
$mapid = count($mappingDetails) > 10 ? $mappingDetails[$mapIdIndex] : -1; //fetching mapid from array
$objAddr = $mappingDetails[$objAddIndex];

	switch ($id) {
		case 1: //avtar
			shell_exec("echo -n '".print_r($_GET,true)."' > avtar.txt");

			$p1 = $p1 * 0.007;
			$p2 = $p2 * 0.007;

			$dataStr = "$p1,$p2";
			$urlStr = "'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0";
			$ssid = 15;
			$rtuid = 1;
			// shell_exec("echo -n '$p1|$p2|' > /www/pages/iec104/data_text/".$objAddr.".txt");
			// shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
			exec("echo -n 2 >/home/root/dip.txt");
			exec("echo -n 1 >/home/root/update.txt");
			echo "done";
			break;

	case 2: //yantra
			shell_exec("echo -n '".print_r($_GET,true)."' > yantra.txt");
			$p1 = $p1 * 0.012;
			$p2 = $p2 * 0.012;

			$dataStr = "$p1,$p2";
			$urlStr = "'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0";

			$ssid = 17;
			$rtuid = 1;
			// shell_exec("echo -n '$p1,$p2,' > /www/pages/iec104/data_text/".$objAddr.".txt");
			// shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
			exec("echo -n 2 >/home/root/dip1.txt");
			exec("echo -n 1 >/home/root/update1.txt");
			echo "done";
			break;

	case 4: //hpcl
		// echo "\nhpcl";
			shell_exec("echo -n '".print_r($_GET,true)."' > hpcl.txt");
			$p1=$p1/1000;
			$p2=$p2/1000;
			$dataStr = "$p1,$p2";
			$urlStr = "'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0";
			$ssid = 16;
			$rtuid = 1;
			// shell_exec("echo -n '$p1,$p2,' > /www/pages/iec104/data_text/".$objAddr.".txt");
			// shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
			exec("echo -n 2 >/home/root/dip2.txt");
			exec("echo -n 1 >/home/root/update2.txt");
			echo "\ndone";
			break;
	case 5: //universal
			shell_exec("echo -n '".print_r($_GET,true)."' > universal.txt");

			$dataStr = "$p1,$p2";
			$urlStr = "'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0";
			$ssid = 18;
			$rtuid = 1;
			// shell_exec("echo -n '$p1,$p2,' > /www/pages/iec104/data_text/".$objAddr.".txt");
			// shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
			exec("echo -n 2 >/home/root/dip3.txt");
			exec("echo -n 1 >/home/root/update3.txt");
			echo "done";
			break;

	case 7: //green
			$p1=$p1/1000;
			$p2=$p2/1000;	
			$p3=$p3/1000;	
			$p4=$p4/1000;
			shell_exec("echo -n '".print_r($_GET,true)."' > green.txt");
					
			$dataStr = "$p1,$p2,$p4,$p3";
			$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
			$ssid = 9;
			$rtuid = 1;

			// shell_exec("echo -n '$p1,$p2,$p4,$p3,' > /www/pages/iec104/data_text/".$objAddr.".txt");
			// shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
			exec("echo -n 2 >/home/root/dip5.txt");
			exec("echo -n 1 >/home/root/update5.txt");        
			echo "done";
			break;
	case "DR1503026": //zodiac
			shell_exec("echo -n '".print_r($_GET,true)."' > zodiac.txt");

			$dataStr = "$p1,$p2,$p3,$p4,$p5,$p6";
			$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
			$ssid = 47;
			$rtuid = 1;

			// shell_exec("echo -n '$p1,$p2,$p3,$p4,$p5,$p6,' > /www/pages/iec104/data_text/".$objAddr.".txt");
			// shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
			exec("echo -n 2 > /home/root/dip12.txt");
			exec("echo -n 1 > /home/root/update12.txt");
			echo "done";
			
			break;
	case "DR00035": //arvind
			shell_exec("echo -n '".print_r($_GET,true)."' > arvind.txt");

			$p1=0 - $p1/1000;
			$p2=0 - $p2/1000;	
			$p1 = round($p1,4);
			$p2 = round($p2,4);

			$dataStr = "$p1,$p2";
			$urlStr = "'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0";
			$ssid = 13;
			$rtuid = 1;
			// shell_exec("echo -n '$p1,$p2,' > /www/pages/iec104/data_text/".$objAddr.".txt");
			// shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
			exec("echo -n 2 >/home/root/dip6.txt");
			exec("echo -n 1 >/home/root/update6.txt");
			echo "done";
			break;
	case "DR00003": //aia
			shell_exec("echo -n '".print_r($_POST,true)."' > aia.txt");

			$p3 = $d["RAW MW-1"];                                                                                                                                                                                
			$p4 = $d["RAW MVAR-1"]; 

			$p1=$p1/1000;                                                                                                                       
			$p2=$p2/1000;                                                                                                                       
			
			$p1=round($p1,4);                                                         
			$p2=round($p2,4);                                                         
			$p3=round($p3,4);                                                    
			$p4=round($p4,4);   

			$dataStr = "$p1,$p2,$p3,$p4";
			$urlStr = "'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0";
			$ssid = 14;
			$rtuid = 1;
			// shell_exec("echo -n '$p1,$p2,$p3,$p4,' > /www/pages/iec104/data_text/".$objAddr.".txt");
			// shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
			exec("echo -n 2 > /home/root/dip4.txt");                                    
			exec("echo -n 1 > /home/root/update4.txt");  
			echo "done";  
			break;
	case "DR1505RTU08": //vijapura
			shell_exec("echo -n '".print_r($_GET,true)."' > vijapura.txt");

			$p1=$p1/1000;                                                                                                                       
			$p2=$p2/1000;                                                                                                                       
			$p3=$p3/1000;                                                                                                                       
			$p4=$p4/1000;
			$p5=$p7/10;
			$p6=$p8;
			$p1=round($p1,4);                                                         
			$p2=round($p2,4);                                                         
			$p3=round($p3,4);                                                    
			$p4=round($p4,4);  

			$dataStr = "$p1,$p2,$p3,$p4,$p5,$p6";
			$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
			$ssid = 42;
			$rtuid = 1;

			// shell_exec("echo -n '$p1,$p2,$p3,$p4,$p5,$p6,' > /www/pages/iec104/data_text/".$objAddr.".txt");
			// shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
			exec("echo -n 2 > /home/root/dip11.txt");                                       
			exec("echo -n 1 > /home/root/update11.txt");                                    
			echo "done";                         
			break;
	case "DR1505RTU06": //gpcl

			shell_exec("echo -n '".print_r($_GET,true)."' > gpcl.txt");

			$p1=$p1/1000;                                                                                                                       
			$p2=$p2/1000;                                                                                                                       
			$p3=$p3/1000;                                                                                                                       
			$p4=$p4/1000;
			
			$p1=round($p1,4);                                                         
			$p2=round($p2,4);                                                         
			$p3=round($p3,4);                                                    
			$p4=round($p4,4);  

			$dataStr = "$p1,$p2,$p3,$p4,$p5,$p6";
			$urlStr = "'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4";
			$ssid = 34;
			$rtuid = 1;
			// shell_exec("echo -n '$p1,$p2,$p3,$p4,$p5,$p6,' > /www/pages/iec104/data_text/".$objAddr.".txt");
			// shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
			exec("echo -n 2 > /home/root/dip10.txt");                                                                                                  
			exec("echo -n 1 > /home/root/update10.txt"); 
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

shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=$ssid'&'rtuid=$rtuid'&$urlStr");
shell_exec("echo -n '$dataStr' > /www/pages/iec104/data_text/id".$rowid.".txt"); //
shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$mapid.".txt");

/**
 * Returns mapping details for given rowid
 */
function getMappingDetails($id)
{
	$output = shell_exec("sqlite3 /www/pages/iec104/db/iec104 \"SELECT map.*,m_str.rowid,m_str.client_id as rowid FROM map INNER JOIN modbus_str AS m_str ON map.mapid = m_str.map WHERE m_str.client_id = '".$id."'\"");
	// $output = shell_exec("sqlite3 /www/pages/iec104/db/iec104 \"Select * from map where description = '".$description."'\"");
	shell_exec("echo `date`:'".$output."' >> /www/pages/log.txt");
	// echo $output."\n";
	// print_r(explode("\n",$output));

	$lines = explode("\n",$output);
	$mappedDevice = [];
	foreach ($lines as $line) {
			$colArr = explode("|",trim($line));
			if(count($colArr) > 10){
					
					return $colArr;
			}
			return [];
	}

}


?>

