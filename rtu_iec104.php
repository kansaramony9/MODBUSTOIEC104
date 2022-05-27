<?php
/**
 * Returns mapping details for given rowid
 */
function getMappingDetails($id)
{
        
       
        $description = "";
        switch ($id) {
                case 1:
                        $description = 'Avtar_analog';
                        break;
                case 2:
                        $description = 'yantra_analog';
                        break;
                case 3:
                        $description = 'hpcl_analog';
                        break;
                case 4:
                        $description = 'universal_analog';
                        break;
                case 5:
                        $description = 'green_analog';
                        break;
                case 6:
                        $description = 'zodiac_analog';
                        break;
                case 7:
                        $description = 'arvind_analog';
                        break;
                case 8:
                        $description = 'aia_analog';
                        break;
                case 9:
                        $description = 'vijapura_analog';
                        break;
                case 10:
                        $description = 'gpcl-modhera_analog';
                        break;
                case 11:
                        $description = 'khadol_analog';
                        break;
                case 12:
                        $description = 'bhordu_analog';
                        break;
                case 13:
                        $description = 'babsar_analog';
                        break;
                default:
                        $description = "";
                        echo "No matching id found!";
                        exit();
                        break;
        }


        $output = shell_exec("sqlite3 /www/pages/iec104/db/iec104 \"SELECT map.*,m_str.rowid as rowid FROM map INNER JOIN modbus_str AS m_str ON map.mapid = m_str.map WHERE map.description = '".$description."'\"");
        // $output = shell_exec("sqlite3 /www/pages/iec104/db/iec104 \"Select * from map where description = '".$description."'\"");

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

// print_r($_GET);
$id = $_GET["id"];
$p1 = $_GET["p1"];                                                               
$p2 = $_GET["p2"];                                                               
$p3 = $_GET["p3"];                                                               
$p4 = $_GET["p4"];
$p5 = $_GET["p5"];
$p6 = $_GET["p6"];

$locationId = [];
$mapIndex = 1;
$descriptionIndex = 3;
$objAddIndex = 6;
$mapIdIndex = 1;

$mappingDetails = getMappingDetails(intval($id));
// echo $mappingDetails[$objAddIndex];
$rowid = count($mappingDetails) > 10 ? $mappingDetails[count($mappingDetails) - 1] : -1; //fetching rowid from array
$mapid = count($mappingDetails) > 10 ? $mappingDetails[$mapIdIndex] : -1; //fetching mapid from array
$objAddr = $mappingDetails[$objAddIndex];
$dataStr = "";
switch (intval($id)) {
        case 1: //avtar
                shell_exec("echo -n '".print_r($_GET,true)."' > avtar.txt");

                $dataStr = "$p1,$p2";
                // shell_exec("echo -n '$p1|$p2|' > /www/pages/iec104/data_text/".$objAddr.".txt");
                // shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
                exec("echo -n 2 >/home/root/dip.txt");
                exec("echo -n 1 >/home/root/update.txt");
                echo "done";
                break;

        case 2: //yantra
                shell_exec("echo -n '".print_r($_GET,true)."' > yantra.txt");
                $dataStr = "$p1,$p2";
                // shell_exec("echo -n '$p1,$p2,' > /www/pages/iec104/data_text/".$objAddr.".txt");
                // shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
                exec("echo -n 2 >/home/root/dip1.txt");
                exec("echo -n 1 >/home/root/update1.txt");
                echo "done";
                break;
        case 3: //hpcl
                // echo "\nhpcl";
                $dataStr = "$p1,$p2";
                shell_exec("echo -n '".print_r($_GET,true)."' > hpcl.txt");

                // shell_exec("echo -n '$p1,$p2,' > /www/pages/iec104/data_text/".$objAddr.".txt");
                // shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
                exec("echo -n 2 >/home/root/dip2.txt");
                exec("echo -n 1 >/home/root/update2.txt");
                echo "\ndone";
                break;
        case 4: //universal
                shell_exec("echo -n '".print_r($_GET,true)."' > universal.txt");

                $dataStr = "$p1,$p2";
                // shell_exec("echo -n '$p1,$p2,' > /www/pages/iec104/data_text/".$objAddr.".txt");
                // shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
                exec("echo -n 2 >/home/root/dip3.txt");
                exec("echo -n 1 >/home/root/update3.txt");
                echo "done";
                break;

        case 5: //green
                shell_exec("echo -n '".print_r($_GET,true)."' > green.txt");
                        
                $dataStr = "'$p1,$p2,$p4,$p3";
                // shell_exec("echo -n '$p1,$p2,$p4,$p3,' > /www/pages/iec104/data_text/".$objAddr.".txt");
                // shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
                exec("echo -n 2 >/home/root/dip5.txt");
                exec("echo -n 1 >/home/root/update5.txt");        
                echo "done";
                break;
        case 6: //zodiac
                shell_exec("echo -n '".print_r($_GET,true)."' > zodiac.txt");

                $dataStr = "$p1,$p2,$p3,$p4,$p5,$p6";
                // shell_exec("echo -n '$p1,$p2,$p3,$p4,$p5,$p6,' > /www/pages/iec104/data_text/".$objAddr.".txt");
                // shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
                exec("echo -n 2 > /home/root/dip12.txt");
                exec("echo -n 1 > /home/root/update12.txt");
                echo "done";
                
                break;
        case 7: //arvind
                $dataStr = "$p1,$p2";
                // shell_exec("echo -n '$p1,$p2,' > /www/pages/iec104/data_text/".$objAddr.".txt");
                // shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
                exec("echo -n 2 >/home/root/dip6.txt");
                exec("echo -n 1 >/home/root/update6.txt");
                echo "done";
                break;
        case 8: //aia
                shell_exec("echo -n '".print_r($_GET,true)."' > aia.txt");

                $dataStr = "$p1,$p2,$p3,$p4";
                // shell_exec("echo -n '$p1,$p2,$p3,$p4,' > /www/pages/iec104/data_text/".$objAddr.".txt");
                // shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
                exec("echo -n 2 > /home/root/dip4.txt");                                    
                exec("echo -n 1 > /home/root/update4.txt");  
                echo "done";  
                break;
        case 9: //vijapura
                shell_exec("echo -n '".print_r($_GET,true)."' > vijapura.txt");

                $dataStr = "$p1,$p2,$p3,$p4,$p5,$p6";
                // shell_exec("echo -n '$p1,$p2,$p3,$p4,$p5,$p6,' > /www/pages/iec104/data_text/".$objAddr.".txt");
                // shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
                exec("echo -n 2 > /home/root/dip11.txt");                                       
                exec("echo -n 1 > /home/root/update11.txt");                                    
                echo "done";                         
                break;
        case 10: //gpcl

                shell_exec("echo -n '".print_r($_GET,true)."' > gpcl.txt");

                $dataStr = "$p1,$p2,$p3,$p4,$p5,$p6";
                // shell_exec("echo -n '$p1,$p2,$p3,$p4,$p5,$p6,' > /www/pages/iec104/data_text/".$objAddr.".txt");
                // shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$rowid.".txt");
                exec("echo -n 2 > /home/root/dip10.txt");                                                                                                  
                exec("echo -n 1 > /home/root/update10.txt"); 
                echo "done";                         
                break;
                 
        default:
                $description = "";
                echo "done";
                exit;
                break;
}

shell_exec("echo -n '$dataStr' > /www/pages/iec104/data_text/".$objAddr.".txt"); //
shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt".$mapid.".txt");
?>

