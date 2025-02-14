<?php
require_once 'controller/db_connection.php';

class Modbusconfig_tcp
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }

    /**
     * Returns all types of connections 
     */
    public function getAll()
    {
        $q4 = "select * from modbusconfig_tcp order by rowid";
        $re4 = $this->db->query($q4);
        $deviceList = array();
        while ($r4 = $re4->fetchArray(SQLITE3_ASSOC)) {
            $deviceList[$r4['connection_type']] = $r4;
        }
        return $deviceList;
    }

    /**
     * Insert modbus device ip and port details for given row id
     */
    public function insertModbusConnection($newDeviceDetails)
    {

        $q1 = "Insert into modbusconfig_tcp (`rowid`,`ip`,`port`)
        values ('" . $newDeviceDetails["rowid"] . "','" . $newDeviceDetails["ip"] . "','" . $newDeviceDetails["port"] . "')";

        $re1 = $this->db->exec($q1);
        if (!$re1) {
            echo $this->db->lastErrorMsg();
            return "Fail";
        } else {
            //echo $db->changes(), "updated successfully\n";
            return "success";
        }
    }

    public function updateModbusConnection($deviceDetails)
    {

        $q1 = "Update modbusconfig_tcp set `ip`='" . $deviceDetails["ip"] . "',`port`='" . $deviceDetails["port"] . "' where rowid='" . $deviceDetails["rowid"] . "'";

        $re = $this->db->exec($q1);
        if (!$re) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            return "success";
            //echo $db->changes(), "updated successfully\n";
        }
    }

    public function delete($rowId)
    {
        $del = "delete from modbusconfig_tcp where rowid='" . $rowId . "' ";
        $red = $this->db->exec($del);


        if (!$red) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return "success";
        }
    }
    public function isIPExists($ip, $rowId = null)
    {

        $q4 = "select * from modbusconfig_tcp where `ip` = '$ip' and rowid != '$rowId'";

        $re4 = $this->db->query($q4);

        //for result not present array count is 1
        if (count($re4->fetchArray()) == 1) {
            return false;
        }

        return true;
    }
    public function isRowPresent($rowId)
    {
        $q4 = "select * from modbusconfig_tcp where rowid != '$rowId'";

        $re4 = $this->db->query($q4);

        $res = $re4->fetchArray(SQLITE3_ASSOC);

        //for result not present array count is 1
        if (($res == false)  || (count($res) == 0)) {
            return false;
        }

        return true;
    }
}
