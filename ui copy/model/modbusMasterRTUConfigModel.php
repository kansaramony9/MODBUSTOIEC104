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

        $q1 = "Select * from modbusconfig_rtu order by srno";
        $re1 = $this->db->query($q1);
        //$details = $re1->fetchArray(SQLITE3_ASSOC);
        $details = [];
        if (!$re1) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            while($row = $re1->fetchArray(SQLITE3_ASSOC)) {
                $details[$row["connection_type"]] = $row;
            }

            //echo $this->db->changes(), "updated successfully\n";
            return $details;
        }
    }

    public function updateConfig($updatedConfigDetails)
    {
        $q1 = "Update modbusconfig_rtu set `baudrate` = '" . $updatedConfigDetails['baudrate'] . "',serial_port = '" . $updatedConfigDetails['serial_port'] . "',parity = '" . $updatedConfigDetails['parity'] . "' WHERE connection_type = '".$updatedConfigDetails['connection_type']."'";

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
