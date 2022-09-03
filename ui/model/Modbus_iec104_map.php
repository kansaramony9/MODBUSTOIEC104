<?php
require_once 'controller/db_connection.php';

class Modbus_iec104_map
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }
   

    public function getAllListByRowid()
    {
        $mappingList = array();
        $q7 = "SELECT * FROM modbus_iec104_map ORDER BY rowid";
        $re8 = $this->db->query($q7);
        while ($r5 = $re8->fetchArray(SQLITE3_ASSOC)) {
            $mappingList[$r5['rowid']] = $r5;
        }
        return $mappingList;
    }

    public function getBitMaskingRowsByModbusAddr($modbusAddr)
    {
        $mappingList = array();
        $q7 = "SELECT * FROM modbus_iec104_map WHERE modbus_addr = '$modbusAddr'";
        $re8 = $this->db->query($q7);
        while ($r5 = $re8->fetchArray(SQLITE3_ASSOC)) {
            $mappingList[] = $r5;
        }
        return $mappingList;
    }

    public function getModbusMappingByRowId($rowId)
    {
        $mappingList = array();
        $q7 = "SELECT * FROM modbus_iec104_map WHERE rowid = '$rowId' ORDER BY modbus_addr,bit_no";
        $re8 = $this->db->query($q7);
        while ($r5 = $re8->fetchArray(SQLITE3_ASSOC)) {
            $mappingList[] = $r5;
        }
        return $mappingList;
    }

    public function getLastInsertModbusAddress()
    {
        $lastObjectAddr = 3000;
        $q7 = "SELECT object_address FROM modbus_iec104_map ORDER BY object_address LIMIT 1";
        $re8 = $this->db->query($q7);
        while ($r5 = $re8->fetchArray(SQLITE3_ASSOC)) {
            $lastObjectAddr = $r5['object_address'];
        }
        return $lastObjectAddr;
    }

    public function getObjectAddressList()
    {
       
        $lastObjectAddr = [];
        $q7 = "SELECT object_address FROM modbus_iec104_map ORDER BY object_address";
        $re8 = $this->db->query($q7);
        while ($r5 = $re8->fetchArray(SQLITE3_ASSOC)) {
            $lastObjectAddr[] = $r5['object_address'];
        }
        if(count($lastObjectAddr) < 1){
            
            return "false";
        }
        
        return $lastObjectAddr;
    }

    public function deleteMappingByRowId($rowid)
    {
        $del = "DELETE FROM modbus_iec104_map WHERE rowid='" . $rowid . "' ";
        $red = $this->db->exec($del);
        if (!$red) {
            // // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            return "success";
        }
    }

    public function deleteMappingByMapId($mapid)
    {
        $dee111 = "DELETE FROM modbus_iec104_map where mapid='" . $mapid . "' ";

        $red222 = $this->db->exec($dee111);
        
        if (!$red222) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $db->changes(), "updated successfully\n";
            return "success";
        }
    }

    public function updateMappingDetails($details)
    {
        $q1 = "Update map set `device`='" . $details['device'] . "',`description`='" . $details['description'] . "',`slave_type`='" . $details['slave_type'] . "',
        `address_type`='" . $details['address_type'] . "',`object_address`='" . $details['object_address'] . "',`points`='" . $details['points'] . "',`lower_limit`='" . $details['lower_limit'] . "',`upper_limit`='" . $details['upper_limit'] . "',`group_id`='" . $details['group_id'] . "',`periodic_level`='" . $details['periodic_level'] . "',`percentage`='" . $details['percentage'] . "',`updateon`='" . $details['updateon'] . "',`b_yintercept`='" . $details['b_yintercept'] . "',`slope`='" . $details['slope'] . "',`event_log`='" . $details['event_log'] . "' where mapid='" . $details['mapid'] . "' ";

        $re1 = $this->db->exec($q1);
        if (!$re1) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $db->changes(), "updated successfully\n";
            return "success";
        }
    }

    public function updateScalingValues($details)
    {
        $q1 = "UPDATE map SET `b_yintercept`='" . $details['b_yintercept'] . "',`slope`='" . $details['slope'] . "' WHERE mapid='" . $details['mapid'] . "' ";

        $re1 = $this->db->exec($q1);
        if (!$re1) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $db->changes(), "updated successfully\n";
            return "success";
        }
    }

    public function addMappingDetails($details)
    {
        $q1 = "Insert into map (`mapid`,`device`,`description`,`slave_type`,`address_type`,`object_address`,`points`,`lower_limit`,`upper_limit`,
        `group_id`,`periodic_level`,`percentage`,`updateon`,`b_yintercept`,`slope`,`event_log`) values ('" . $details['mapid'] . "','" . $details['device'] . "','" . $details['description'] . "','" . $details['slave_type'] . "','" . $details['address_type'] . "','" . $details['object_address'] . "','" . $details['points'] . "','" . $details['lower_limit'] . "','" . $details['upper_limit'] . "',
            '" . $details['group_id'] . "','" . $details['periodic_level'] . "','" . $details['percentage'] . "','" . $details['updateon'] . "','" . $details['b_yintercept'] . "','" . $details['slope'] . "','" . $details['event_log'] . "')";

        $re1 = $this->db->exec($q1);
        if (!$re1) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $db->changes(), "updated successfully\n";
            return "success";
        }
    }

    public function resetAutoIncrement()
    {
        $q1 = "UPDATE `sqlite_sequence` SET `seq` = 0 WHERE `name` = 'map'";
        $re1 = $this->db->exec($q1);
    }

    public function isAddressAvailable($searchAddr, $mapid = null)
    {
        $searchAddr = intval($searchAddr);
        $q3 = "SELECT * FROM map WHERE mapid!='$mapid'";
        $re3 = $this->db->query($q3);

        while ($r3 = $re3->fetchArray(SQLITE3_ASSOC)) {
            $startAdd = intval($r3['object_address']);
            $regCount = intval($r3['points']) - 1;
            // echo "$startAdd , $regCount";

            $addrArr = range($startAdd, $startAdd + $regCount);
            // echo "\n" . print_r($addrArr, true);

            if (in_array($searchAddr, $addrArr)) {
                return true;
            }
        }
        return false;
    }

    public function checkBitMasking($rowid,$modbusAddr,$bitList){

    }
    public function checkModbusAddress($rowid,$addrList){

    }
    public function checkObjectAddress($objectAddressList){

    }

    public function getUnmappedBitList($rowid,$modbusAddr){
        
    }
    public function getUnmappedModbusAddr($rowid){

    }
    public function getUnmappedObjectAddress(){

    }
}
