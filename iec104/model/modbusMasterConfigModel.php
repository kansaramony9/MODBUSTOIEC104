<?php

require_once 'controller/db_connection.php';

class ModbusMasterConfigModel
{
    public $db;

    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }

    public function getConfigurations()
    {
        $configList = array();
        $q1 = "Select * from modbusconfig ";
        $re1 = $this->db->query($q1);

        while ($r4 = $re1->fetchArray(SQLITE3_ASSOC)) {
            $configList[$r4['port']] = $r4;
        }

        if (count($configList) == 0) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return $configList;
        }
    }

    public function getEnabledPorts()
    {
        $enabledPorts = array();
        $q1 = "Select port from modbusconfig where enable = '1'";
        $re1 = $this->db->query($q1);

        while ($r4 = $re1->fetchArray(SQLITE3_ASSOC)) {
            array_push($enabledPorts, $r4["port"]);
        }

        if (count($enabledPorts) == 0) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return $enabledPorts;
        }
    }

    public function updateConfig($updateConfigDetails)
    {
        $q1 = "Update modbusconfig set `baudrate` = '" . $updateConfigDetails['baudrate'] . "',`enable` = '" . $updateConfigDetails['enable'] . "' where `port` =  '" . $updateConfigDetails['port'] . "'";

        $details = $this->db->query($q1);
        if (!$details) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return "success";
        }
    }

    public function setPortEnableProp($updateConfigDetails)
    {
        $q1 = "Update modbusconfig set `enable` = '" . $updateConfigDetails['enable'] . "' where `port` =  '" . $updateConfigDetails['port'] . "'";

        $details = $this->db->query($q1);
        if (!$details) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return "success";
        }
    }
}
