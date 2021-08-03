<?php
require_once 'controller/db_connection.php';

class modbus_str
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }
    public function getAllModbusDevice()
    {
        $q4 = "select * from modbus_str order by rowid";
        $re4 = $this->db->query($q4);
        $deviceList = array();
        while ($r4 = $re4->fetchArray(SQLITE3_ASSOC)) {
            $deviceList[$r4['rowid']] = $r4;
        }
        return $deviceList;
    }

   

    public function getDeviceInfo($rowid)
    {
        $getMapQuery = "select * from modbus_str where rowid='" . $rowid . "'";
        $getMapInfo = $this->db->query($getMapQuery);
        $r3 = $getMapInfo->fetchArray(SQLITE3_ASSOC);
        return $r3;
    }


    public function listByModelIdModbusid($modelDetailsId,$modelModbusId)
    {
        $getMapQuery = "select * from modbus_str where model_details_id='" . $modelDetailsId . "' and model_modbus_id='" . $modelModbusId . "' order by rowid";
        $re4 = $this->db->query($getMapQuery);
        $deviceList = array();
        while ($r4 = $re4->fetchArray(SQLITE3_ASSOC)) {
            $deviceList[$r4['rowid']] = $r4;
        }
        return $deviceList;
    }
    public function getListByModelId($modelDetailsId)
    {
        $getMapQuery = "select * from modbus_str where model_details_id='" . $modelDetailsId . "' order by rowid";
        $r3 = $this->db->query($getMapQuery);
        $list = array();
        while ($r4 = $r3->fetchArray(SQLITE3_ASSOC)) {
            $list[$r4['rowid']] = $r4;
        }
        return $list;
    }
    public function getListBySlaveId($slaveId)
    {
        $getMapQuery = "select * from modbus_str where sid='" . $slaveId . "' order by rowid";
        $r3 = $this->db->query($getMapQuery);
        $list = array();
        while ($r4 = $r3->fetchArray(SQLITE3_ASSOC)) {
            $list[$r4['rowid']] = $r4;
        }
        return $list;
    }
    public function deleteByModelModbusId($modelModbusId)
    {
        $del = "delete from modbus_str where model_modbus_id='" . $modelModbusId . "' ";
        $red = $this->db->exec($del);
        if (empty($this->getAllModbusDevice())) {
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
        $del = "delete from modbus_str where model_details_id='" . $modelDetailsId . "' ";
        $red = $this->db->exec($del);
        if (empty($this->getAllModbusDevice())) {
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
    public function deleteBySlaveId($slaveId)
    {
        $del = "delete from modbus_str where sid='" . $slaveId . "' ";
        $red = $this->db->exec($del);
        if (empty($this->getAllModbusDevice())) {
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
    public function delete($rowId)
    {
        $del = "delete from modbus_str where rowid='" . $rowId . "' ";
        $red = $this->db->exec($del);
        if (empty($this->getAllModbusDevice())) {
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
    public function updateSlaveId($modelDetailsId,$slaveId)
    {
        $up = "update modbus_str set sid='$slaveId' where model_details_id='$modelDetailsId'";
        $rreup = $this->db->exec($up);
        if (!$rreup) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return "success";
        }

    }

    public function updateDevice($deviceDetails)
    {

        $q1 = "Update modbus_str set `sid`='" . $deviceDetails["sid"] . "',`fun`='" . $deviceDetails["fun"] . "',`data_format`='" . $deviceDetails["data_format"] . "',`sadd`='" . $deviceDetails["sadd"] . "',`sadd_H`='" . $deviceDetails["sadd_H"] . "',`sadd_L`='" . $deviceDetails["sadd_L"] . "',`points`='" . $deviceDetails["points"] . "',`len`='" . $deviceDetails["len"] . "',`description`='" . $deviceDetails["description"] . "',`crc`='" . $deviceDetails["crc"] . "',`crc_H`='" . $deviceDetails["crc_H"] . "', `crc_L`='" . $deviceDetails["crc_L"] . "'  where rowid='" . $deviceDetails["rowid"] . "'";

        $re = $this->db->exec($q1);
        if (!$re) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            return "success";
            //echo $db->changes(), "updated successfully\n";
        }
    }
    public function insertDevice($newDeviceDetails)
    {

        $q1 = "Insert into modbus_str (`sid`,`model_details_id`,`model_modbus_id`,`fun`,`data_format`,`sadd`,`sadd_H`,`sadd_L`,`len`,`points`,`description`,`crc`,`crc_H`,`crc_L`)
        values ('" . $newDeviceDetails["sid"] . "','" . $newDeviceDetails["model_details_id"] . "','" . $newDeviceDetails["model_modbus_id"] . "','" . $newDeviceDetails["fun"] . "','" . $newDeviceDetails["data_format"] . "','" . $newDeviceDetails["sadd"] . "','" . $newDeviceDetails["sadd_H"] . "','" . $newDeviceDetails["sadd_L"] . "','" . $newDeviceDetails["len"] . "','" . $newDeviceDetails["points"] . "','" . $newDeviceDetails["description"] . "','" . $newDeviceDetails["crc"] . "','" . $newDeviceDetails["crc_H"] . "','" . $newDeviceDetails["crc_L"] . "')";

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
        $q1 = "UPDATE `sqlite_sequence` SET `seq` = 0 WHERE `name` = 'modbus_str'";
        $re1 = $this->db->exec($q1);

    }

}
