<?php
$id = $_GET["id"];
$p0 = $_GET["p0"];
$p1 = $_GET["p1"];
$p2 = $_GET["p2"];
$p3 = $_GET["p3"];

if ($id == 66) { //simba
    shell_exec("echo -n '" . print_r($_GET, true) . "' > simba.txt");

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


    $p0 = $p0;
    $p1 = $p1;
    $p2 = $p2;
    $p3 = $p3;

    $p0 = round($p0, 3);
    $p1 = round($p1, 3);
    $p2 = round($p2, 3);
    $p3 = round($p3, 3);

    $dataStr = "$p0,$p1,$p2,$p3";

    exec("echo -n 1 >/home/root/dip30.txt");
    exec("echo -n 1 >/home/root/update30.txt");

    shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=66'&'rtuid=1'&'p0=$p0'&'p1=$p1'&'p2=$p2'&'p3=$p3");
    shell_exec("echo -n '$dataStr' > /www/pages/iec104/data_text/id" . $rowid . ".txt"); //
    shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt" . $mapid . ".txt");
}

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
