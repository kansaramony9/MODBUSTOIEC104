<?php

/**
 * Returns mapping details for given client id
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
/**
 * Returns di status mapping details for given rowid
 */
function getDigitalInputMappingDetails($id)
{
    $output = shell_exec("sqlite3 /www/pages/iec104/db/iec104 \"SELECT map.*,m_str.rowid,m_str.client_id as rowid FROM map INNER JOIN modbus_str AS m_str ON map.mapid = m_str.map WHERE m_str.client_id = '" . $id . "' AND m_str.fun = 1\"");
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
