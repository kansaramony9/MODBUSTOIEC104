<?php
include_once "commonFunctions.php";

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

    /* Updating Analog modbus data and nt flag of iec104 for given client id*/
    shell_exec("echo -n '$dataStr' > /www/pages/iec104/data_text/id" . $rowid . ".txt"); //
    shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt" . $mapid . ".txt");

    /* Updating Digital modbus data and nt flag of iec104 for given client id*/
    shell_exec("echo -n '1' > /www/pages/iec104/data_text/id" . $digitalRowId . ".txt");
    // shell_exec("echo -n \"0\" > /www/pages/iec104/data_text/nt" . $digitalMapId . ".txt");
}
