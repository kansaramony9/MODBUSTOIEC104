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
        $q7 = "SELECT * FROM modbus_iec104_map WHERE rowid = '$rowId' ORDER BY srno";
        // $q7 = "SELECT * FROM modbus_iec104_map WHERE rowid = '$rowId' ORDER BY modbus_addr,object_address";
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

    public function getObjectAddressList($mapid)
    {
       
        $lastObjectAddr = [];
        $q7 = "SELECT DISTINCT object_address FROM modbus_iec104_map WHERE mapid != '$mapid' ORDER BY object_address ";
        $re8 = $this->db->query($q7);
        while ($r5 = $re8->fetchArray(SQLITE3_ASSOC)) {
            $lastObjectAddr[] = intval($r5['object_address']);
        }

        $aidiObjectAddrList = $this->getAnalogDigitalMappedObjectList($mapid);

        if(count($lastObjectAddr) < 1){
            $lastObjectAddr = "false";
        }

        if(is_array($lastObjectAddr) && is_array($aidiObjectAddrList)){
            return array_merge($lastObjectAddr,$aidiObjectAddrList); 
        }else if(is_array($lastObjectAddr)){
            return $lastObjectAddr;
        }else if(is_array($aidiObjectAddrList)){
            return $aidiObjectAddrList;
        }

      
        
        return "false";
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

    public function addMappingDetails($insertValuesStr)
    {
        $q1 = "INSERT INTO modbus_iec104_map VALUES $insertValuesStr";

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
        $q3 = "SELECT * FROM modbus_iec104_map WHERE mapid!='$mapid'";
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

    /**
     * Returns true if bit list is already mapped for given rowid and modbus address into db.
     */
    public function checkBitMasking($rowid,$modbusAddr,$bitList,$mapid = -2){

        $bitListStr = join(",",$bitList);
        $bitListStr = rtrim($bitListStr,',');
        $q3 = "SELECT COUNT(*) AS total FROM modbus_iec104_map WHERE mapid != '$mapid' AND rowid = '$rowid' AND modbus_addr = '$modbusAddr' AND bit_no IN ($bitListStr)";
        $re3 = $this->db->query($q3);
        $res = $re3->fetchArray(SQLITE3_ASSOC);
        
        return intval($res['total']) != 0 ? true : false;
    }

    /**
     * Returns true if modbus address list is already mapped for given rowid into db.
     */
    public function checkModbusAddress($rowid,$addrList,$mapid = -2){
        $addrListStr = join(",",$addrList);
        $addrListStr = rtrim($addrListStr,',');
        $q3 = "SELECT COUNT(*) AS total FROM modbus_iec104_map WHERE mapid != '$mapid' AND rowid = '$rowid' AND modbus_addr IN ($addrListStr)";
        $re3 = $this->db->query($q3);
        $res = $re3->fetchArray(SQLITE3_ASSOC);
        
        return intval($res['total']) != 0 ? true : false;
    }

    /**
     * Returns true if object address list is already mapped into db.
     */
    public function checkObjectAddress($objectAddressList,$mapid = -2){
        $addrListStr = join(",",$objectAddressList);
        $addrListStr = rtrim($addrListStr,',');
        $q3 = "SELECT COUNT(*) AS total FROM modbus_iec104_map WHERE mapid != '$mapid' AND object_address IN ($addrListStr)";
        $re3 = $this->db->query($q3);
        $res = $re3->fetchArray(SQLITE3_ASSOC);

        $res['total'] += $this->getAnalogDigitalMappedObjectCount($objectAddressList);
        
        return intval($res['total']) != 0 ? true : false;
    }

    public function getAnalogDigitalMappedObjectCount($objectAddressList)
    {
   
        $addrListStr = join(",",$objectAddressList);
        $addrListStr = rtrim($addrListStr,',');
        $q3 = "SELECT  COUNT(*) AS total FROM card INNER JOIN map ON card.map = map.mapid WHERE map.object_address IN ($addrListStr)";
        $re3 = $this->db->query($q3);
        $res = $re3->fetchArray(SQLITE3_ASSOC);

        return $res['total'];
    }
   
    public function getAnalogDigitalMappedObjectList($mapid)
    {
       
        $lastObjectAddr = [];
        // $q7 = "SELECT DISTINCT object_address FROM map WHERE mapid != '$mapid' ORDER BY object_address ";
        $q7 = "SELECT DISTINCT map.object_address FROM card INNER JOIN map ON card.map = map.mapid WHERE mapid != '$mapid' ORDER BY object_address";

        $re8 = $this->db->query($q7);
        while ($r5 = $re8->fetchArray(SQLITE3_ASSOC)) {
            $lastObjectAddr[] = intval($r5['object_address']);
        }

        if(count($lastObjectAddr) < 1){
            return "false";
        }
        
        
        return $lastObjectAddr;
    }
}
