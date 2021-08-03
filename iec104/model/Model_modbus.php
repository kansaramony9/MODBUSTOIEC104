<?php
require_once 'controller/db_connection.php';

class Model_modbus
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }
    public function getAllList()
    {
        $q4 = "select * from model_modbus order by id";
        $re4 = $this->db->query($q4);
        $deviceList = array();
        while ($r4 = $re4->fetchArray(SQLITE3_ASSOC)) {
            $deviceList[$r4['id']] = $r4;
        }
        return $deviceList;
    }


    public function getDeviceInfo($id)
    {
        $getMapQuery = "select * from model_modbus where id='" . $id . "'";
        $getMapInfo = $this->db->query($getMapQuery);
        $r3 = $getMapInfo->fetchArray(SQLITE3_ASSOC);
        return $r3;
    }

    

    public function getModbusByModelId($modelId)
    {
        $getMapQuery = "select * from model_modbus where model_details_id='" . $modelId . "'";
        $re4 = $this->db->query($getMapQuery);
        $deviceList = array();
        while ($r4 = $re4->fetchArray(SQLITE3_ASSOC)) {
            $deviceList[$r4['id']] = $r4;
        }
        return $deviceList;
    }

    
    
    public function insertDevice($newDeviceDetails)
    {

        $q1 = "Insert into model_modbus (`model_details_id`,`function_code`,`data_format`,`sadd`,`points`,`parameter_type`)
        values ('" . $newDeviceDetails["model_details_id"] . "','" . $newDeviceDetails["function_code"] . "',
        '" . $newDeviceDetails["data_format"] . "','" . $newDeviceDetails["sadd"] . "','" . $newDeviceDetails["points"] . "','" . $newDeviceDetails["parameter_type"] . "')";

        $re1 = $this->db->exec($q1);
        if (!$re1) {
            echo $this->db->lastErrorMsg();
            return "Fail";
        } else {
            //echo $db->changes(), "updated successfully\n";
            return "success";

        }
    }

    public function update($deviceDetails)
    {

        $q1 = "Update model_modbus set `function_code`='" . $deviceDetails["function_code"] . "',`data_format`='" . $deviceDetails["data_format"] . "',`sadd`='" . $deviceDetails["sadd"] . "',`points`='" . $deviceDetails["points"] . "',`parameter_type`='" . $deviceDetails["parameter_type"] . "' where id='" . $deviceDetails["id"] . "'";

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
        $del = "delete from model_modbus where id='" . $id . "' ";
        $red = $this->db->exec($del);
        if (empty($this->getAllList())) {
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

    public function deleteByModelId($modelDetailsId)
    {
        $del = "delete from model_modbus where model_details_id='" . $modelDetailsId . "' ";
        $red = $this->db->exec($del);
        if (empty($this->getAllList())) {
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
        $up = "update model_modbus set map='$mapVal' where id='" . $id . "'";
        $rreup = $this->db->exec($up);
        if (!$rreup) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return "success";
        }

    }

    
   
    public function resetAutoIncrement()
    {
        $q1 = "UPDATE `sqlite_sequence` SET `seq` = 0 WHERE `name` = 'model_modbus'";
        $re1 = $this->db->exec($q1);

    }

}
