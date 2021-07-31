<?php
require_once 'controller/db_connection.php';

class Model_details
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }
    public function getAllModels()
    {
        $q4 = "select * from model_details order by id";
        $re4 = $this->db->query($q4);
        $deviceList = array();
        while ($r4 = $re4->fetchArray(SQLITE3_ASSOC)) {
            $deviceList[$r4['id']] = $r4;
        }
        return $deviceList;
    }
    public function getAllModelSlaveList()
    {
        $q4 = "Select distinct b.sid,a.name,a.id FROM model_details as a INNER JOIN modbus_str as b on a.id = b.model_details_id ";
        $re4 = $this->db->query($q4);
        $deviceList = array();
        while ($r4 = $re4->fetchArray(SQLITE3_ASSOC)) {
            $deviceList[] = $r4;
        }
        return $deviceList;
    }
    public function getModelSlaveById($id)
    {
        $q4 = "Select distinct b.sid,a.name,a.id FROM model_details as a INNER JOIN modbus_str as b on a.id = b.model_details_id where a.id = '".$id."';";
        $re4 = $this->db->query($q4);
        
        while ($r4 = $re4->fetchArray(SQLITE3_ASSOC)) {
            $deviceList = $r4;
        }
        return $deviceList;
    }


    public function getDeviceInfo($id)
    {
        $getMapQuery = "select * from model_details where id='" . $id . "'";
        $getMapInfo = $this->db->query($getMapQuery);
        $r3 = $getMapInfo->fetchArray(SQLITE3_ASSOC);
        return $r3;
    }

    public function updateModel($deviceDetails)
    {

        $q1 = "Update model_details set `name`='" . $deviceDetails["name"] . "' where id='" . $deviceDetails["id"] . "'";

        $re = $this->db->exec($q1);
        if (!$re) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            return "success";
            //echo $db->changes(), "updated successfully\n";
        }
    }

    public function delete($id)
    {
        $del = "delete from model_details where id='" . $id . "' ";
        $red = $this->db->exec($del);
        if (empty($this->getAllModels())) {
            $this->resetAutoIncrement();
        }
        if (!$red) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return "success";
        }

    }
    public function updateMap($mapVal, $id)
    {
        $up = "update model_details set map='$mapVal' where id='" . $id . "'";
        $rreup = $this->db->exec($up);
        if (!$rreup) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return "success";
        }

    }

    
    public function insert($newDetails)
    {

        $q1 = "Insert into model_details (`name`) values ('" . $newDetails["name"] . "')";

        $re1 = $this->db->exec($q1);
        if (!$re1) {
            echo $this->db->lastErrorMsg();
            return "Fail";
        } else {
            //echo $db->changes(), "updated successfully\n";
            return "success";

        }
    }
    public function resetAutoIncrement()
    {
        $q1 = "UPDATE `sqlite_sequence` SET `seq` = 0 WHERE `name` = 'model_details'";
        $re1 = $this->db->exec($q1);

    }

}
