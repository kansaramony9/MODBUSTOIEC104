<?php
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


$locationId = [];
$mapIndex = 1;
$descriptionIndex = 3;
$objAddIndex = 6;
$mapIdIndex = 1;
$urlStr2 = "";
$rtuid2 = "";

$mappingDetails = getMappingDetails($id);
// shell_exec("echo `date`:'" . print_r($mappingDetails, true) . "' >> /www/pages/log.txt");
$rowid = count($mappingDetails) > 10 ? $mappingDetails[count($mappingDetails) - 2] : -1; //fetching rowid from array
$mapid = count($mappingDetails) > 10 ? $mappingDetails[$mapIdIndex] : -1; //fetching mapid from array
$objAddr = $mappingDetails[$objAddIndex];

if ($id == 11) {
    shell_exec("echo -n '" . print_r($_GET, true) . "' > solar_semi.txt");

    $p1 = round($p1, 2);
    $p2 = round($p2, 2);
    $p3 = round($p3, 2);
    $p4 = round($p4, 2);
    // shell_exec("echo -n '$p1|$p2|$p3|$p4' > data.txt");

    $dataStr = "$p1,$p2,$p3,$p4";
    shell_exec("echo -n '$dataStr' >> solar_semi.txt");
    exec("echo -n 1 >/home/root/dip1.txt");
    exec("echo -n 1 >/home/root/update.txt");
    shell_exec("echo -n '$dataStr' > /www/pages/iec104/data_text/id" . $rowid . ".txt");
    shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt" . $mapid . ".txt");

    echo "done";
    exit;
}

switch ($id) {
    case 2: //sumilon polyster
        shell_exec("echo -n '" . print_r($_GET, true) . "' > data1.txt");

        $p0 = $p0 / 100000;
        $p1 = $p1 / 100000;
        $p0 = round($p0, 3);
        $p1 = round($p1, 4);


        $dataStr = "$p0,$p1";
        $urlStr = "'p0=$p0'&'p1=$p1'&'p2=0'&'p3=0";
        $ssid = 12;
        $rtuid = 1;

        exec("echo -n 1 >/home/root/dip.txt");
        exec("echo -n 1 >/home/root/update1.txt");
        echo "done";
        break;

    case 3: //tata power
        shell_exec("echo -n '" . print_r($_GET, true) . "' > tatapower.txt");

        $dataStr = "$p1,$p2,$p3,$p4";
        $urlStr = "'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0";
        $ssid = 10;
        $rtuid = 1;
        $urlStr2 = "'p0=$p3'&'p1=$p4'&'p2=0'&'p3=0";
        $rtuid2 = 2;

        exec("echo -n 1 >/home/root/dip2.txt");
        exec("echo -n 1 >/home/root/update2.txt");

        echo "done";
        break;

    case 5: //adani
        shell_exec("echo -n '" . print_r($_POST, true) . "' > adani.txt");

        $p1 = round($p1, 3);
        $p2 = round($p2, 3);
        $p3 = round($p3, 3);
        $p4 = round($p4, 3);
        $p5 = round($p5, 3);
        $p6 = round($p6, 3);
        $p7 = round($p7, 3);
        $p8 = round($p8, 3);


        exec("echo -n 1 >/home/root/dip4.txt");
        exec("echo -n 1 >/home/root/update4.txt");
        shell_exec("curl -m 10 http://139.162.57.9/bitta/dataupload/rtudata.php?ssid=2'&'txid=1'&'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4'&'p4=$p5'&'p5=$p6'&'p6=$p7'&'p7=$p8");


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

//for sending data for 2nd rtu id for same ss if present
if (strlen($urlStr2) > 1) {
    shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=$ssid'&'rtuid=$rtuid2'&$urlStr2");
}
shell_exec("echo -n '$dataStr' >> solar_semi.txt ");
shell_exec("echo -n '$dataStr' > /www/pages/iec104/data_text/id" . $rowid . ".txt"); //
shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt" . $mapid . ".txt");

/**
 * Returns mapping details for given rowid
 */
function getMappingDetails($id)
{
    $output = shell_exec("sqlite3 /www/pages/iec104/db/iec104 \"SELECT map.*,m_str.rowid,m_str.client_id as rowid FROM map INNER JOIN modbus_str AS m_str ON map.mapid = m_str.map WHERE m_str.client_id = '" . $id . "'\"");
    // $output = shell_exec("sqlite3 /www/pages/iec104/db/iec104 \"Select * from map where description = '".$description."'\"");
    // shell_exec("echo `date`:'" . $output . "' >> /www/pages/log.txt");
    // echo $output."\n";
    // print_r(explode("\n",$output));

    $lines = explode("\n", $output);
    $mappedDevice = [];
    foreach ($lines as $line) {
        $colArr = explode("|", trim($line));
        if (count($colArr) > 10) {

            return $colArr;
        }
        return [];
    }
}
