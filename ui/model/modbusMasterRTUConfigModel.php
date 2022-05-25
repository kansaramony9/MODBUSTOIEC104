<?php

require_once 'controller/db_connection.php';

class ModbusMasterRTUConfigModel
{
    public $db;

    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }

    public function getConfigurations()
    {

        $q1 = "Select * from modbusconfig_rtu order by srno desc limit 1";
        $re1 = $this->db->query($q1);
        $details = $re1->fetchArray(SQLITE3_ASSOC);
        if (!$details) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return $details;
        }
    }

    public function updateConfig($updatedConfigDetails)
    {
        $q1 = "Update modbusconfig_rtu set `baudrate` = '" . $updatedConfigDetails['baudrate'] . "',serial_port = '" . $updatedConfigDetails['serial_port'] . "',parity = '" . $updatedConfigDetails['parity'] . "'";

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
