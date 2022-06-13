<?php

function getMappingDetails()
{
    $output = shell_exec("sqlite3 /www/pages/iec104/db/iec104 'SELECT map.*,m_str.rowid as rowid FROM map INNER JOIN modbus_str AS m_str ON map.mapid = m_str.map'");

    // echo $output."\n";
    // print_r(explode("\n",$output));
    $lines = explode("\n",$output);
    $mappedDevice = [];
    foreach ($lines as $line) {
        $colArr = explode("|",trim($line));
        if(count($colArr) > 10){
            $mappedDevice[] = $colArr;
        }
        
    }
    return $mappedDevice;
}



function getRowIds()
{
    
    $output = shell_exec("sqlite3 /www/pages/iec104/db/iec104 'Select rowid from modbus_str'");
    // echo $output."\n";
    print_r(explode("\n",$output));
    $lines = explode("\n",$output);
    $rowidArr = [];
    foreach ($lines as $line) {   
        if(strlen($line)>0){
            $rowidArr[] = trim($line);
        }
    }
    return $rowidArr;
}

function isFileLatest($filePath){
    $allowFileMinutes = 5; //minutes converted to seconds
    $currentTime = new DateTime();
    $currentTime->add(new DateInterval("PT330M"));
    if(!file_exists($filePath)){
        throw new Exception("File not found");
    }
    $fileTime = new DateTime();
    $fileTime->setTimestamp(filemtime($filePath)); //gets file timestamp and sets to Datetime obj
    $fileTime->add(new DateInterval("PT330M"));
    $interval = $currentTime->diff($fileTime);

    $days_passed = $interval->format('%a');
    $hours_diff = $interval->format('%H');
    $minutes_diff = $interval->format('%I');
    $total_minutes = (($days_passed*24 + $hours_diff) * 60 + $minutes_diff);
    echo "\n Current Time : ".$currentTime->format('Y-m-d H:i:s').", File Time: ".$fileTime->format('Y-m-d H:i:s').", Difference(min): ".$total_minutes;
    // echo "\n Current Time : ".$currentTime->format('Y-m-d H:i:s').", File Time: ".$fileTime->format('Y-m-d H:i:s').", Difference(min): ".floatval($timeDiff/60);
    return $total_minutes <= $allowFileMinutes ? true : false;
}


function setNTFlag($rowid,$mapid,$objAddr)
{
    $ntVal = 1;
    try{
        $objAddrFilePath = "/www/pages/iec104/data_text/$objAddr.txt";

        $ntVal = isFileLatest($objAddrFilePath) ? 0 : 1 ;
    }catch(Exception $e){
        $ntVal = 1;
    }
    echo "\n NTValue = $ntVal";
    $output = shell_exec("echo -n \"$ntVal\" > /www/pages/iec104/data_text/nt$mapid.txt");
    
}

$mappedDevices = getMappingDetails();
// $rowids = getRowIds();
$mapIndex = 1;
$descriptionIndex = 3;
$objAddIndex = 6;

// print_r($mappedDevices);

foreach ($mappedDevices as $mapDetails) {
    $mapid = $mapDetails[1];
    $rowid = $mapDetails[count($mapDetails) - 1];
    $objectAddress = $mapDetails[$objAddIndex];

    echo "\n============================================================" ;
    echo "\nRowid = $rowid, Object Address = $objectAddress, Str = ".implode('|',$mapDetails);
    setNTFlag($rowid,$mapid,$objectAddress);
}

?>