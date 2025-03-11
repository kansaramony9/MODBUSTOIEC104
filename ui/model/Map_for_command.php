<?php
require_once 'controller/db_connection.php';

class Map_for_command
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }
    public function getAllASDUTypes()
    {
        $slavetype = array();
        $slaveid = array();
        $q5 = "select * from asdu ";
        $re7 = $this->db->query($q5);
        while ($r5 = $re7->fetchArray(SQLITE3_ASSOC)) {
            array_push($slavetype, $r5['asdu_type']);
            array_push($slaveid, $r5['asduid']);
        }
        return array($slaveid, $slavetype);
    }

    public function getAllMappedList()
    {
        $mappingList = array();
        $q7 = "select * from map_for_command";
        $re8 = $this->db->query($q7);
        while ($r5 = $re8->fetchArray(SQLITE3_ASSOC)) {
            $mappingList[$r5['mapid']] = $r5;
        }
        return $mappingList;
    }

    public function getCommandObjectAddressList($mapid)
    {
       
        $lastObjectAddr = [];
        $q7 = "SELECT DISTINCT object_address FROM map_for_command WHERE mapid != '$mapid' ORDER BY object_address ";
        $re8 = $this->db->query($q7);
        while ($r5 = $re8->fetchArray(SQLITE3_ASSOC)) {
            $lastObjectAddr[] = intval($r5['object_address']);
        }
        if(count($lastObjectAddr) < 1){
            
            return "false";
        }
        
        return $lastObjectAddr;
    }

     /**
     * Returns true if modbus address list is already mapped for given rowid into db.
     */
    public function checkModbusAddress($rowid,$addrList,$mapid = -2){
        $addrListStr = join(",",$addrList);
        $addrListStr = rtrim($addrListStr,',');
        $q3 = "SELECT COUNT(*) AS total FROM map_for_command WHERE mapid != '$mapid' AND device = '$rowid' AND ((operate_p1 IN ($addrListStr)) OR (operate_p2 IN ($addrListStr)))";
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
        $q3 = "SELECT COUNT(*) AS total FROM map_for_command WHERE mapid != '$mapid' AND object_address IN ($addrListStr)";
        $re3 = $this->db->query($q3);
        $res = $re3->fetchArray(SQLITE3_ASSOC);

        return intval($res['total']) != 0 ? true : false;
    }

      /**
     * Returns true if ip is already mapped into db.
     */
    public function checkForIP($ip,$mapid = -2){
      
        $q3 = "SELECT COUNT(*) AS total FROM map_for_command WHERE mapid != '$mapid' AND ip = '$ip'";
        $re3 = $this->db->query($q3);
        $res = $re3->fetchArray(SQLITE3_ASSOC);

        return intval($res['total']) != 0 ? true : false;
    }

    
      /**
     * Returns true if ip is already mapped into db.
     */
    public function checkForRelay($ip, $relay1, $relay2, $mapid = -2){
        $alreadyMappedRelays = [];
        $q3 = "SELECT operate_p1,operate_p2,ip FROM map_for_command WHERE mapid != '$mapid' AND ip = '$ip'";
        $re3 = $this->db->query($q3);
        // $res = $re3->fetchArray(SQLITE3_ASSOC);

        // if(intval($res['total']) == 0)
        // {
        //     false;
        // }

        while ($r5 = $re3->fetchArray(SQLITE3_ASSOC)) {
            if($r5["operate_p1"] != "null")
            {
                $alreadyMappedRelays[] = intval($r5['operate_p1']);
            }

            if($r5["operate_p2"] != "null")
            {
                $alreadyMappedRelays[] = intval($r5['operate_p2']);
            }
        }

        if(in_array($relay1, $alreadyMappedRelays) || in_array($relay2, $alreadyMappedRelays) )
        {
            return true;
        }
        

        return false;
    }

    public function getAllMappingListByRowId($rowid)
    {
        $q7 = "select * from map_for_command WHERE device = '$rowid'";
        $re8 = $this->db->query($q7);
        $r5 = $re8->fetchArray(SQLITE3_ASSOC);
        if(count($r5) != 0){
            return $r5;
        }
        return false;
    }

    public function getAllListByRowid()
    {
        $mappingList = array();
        $q7 = "select map.* from modbus_str m_str INNER JOIN map ON m_str.map = map.mapid ORDER BY m_str.rowid";
        // $q7 = "select * from map ORDER BY device";
        $re8 = $this->db->query($q7);
        while ($r5 = $re8->fetchArray(SQLITE3_ASSOC)) {
            $mappingList[$r5['device']] = $r5;
        }
        return $mappingList;
    }

    public function deleteMappingByRowId($rowid)
    {
        $del = "delete from map_for_command where device='" . $rowid . "' ";
        $red = $this->db->exec($del);
        if (!$red) {
            // // echo $this->db->lastErrorMsg();

            return "fail";
        } else {

            return "success";
        }
    }

    public function deleteMappingByDevice($device)
    {
        $dee111 = "delete from map where device='" . $device . "' ";
        $red222 = $this->db->exec($dee111);
        if (!$red222) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {

            return "success";
        }
    }

    public function deleteMappingByMapId($mapid)
    {
        $dee111 = "delete from map_for_command where mapid='" . $mapid . "' ";

        $red222 = $this->db->exec($dee111);
        if (empty($this->getAllMappedList())) {
            $this->resetAutoIncrement();
        }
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
        $q1 = "Update map_for_command set `device`='" . $details['device'] . "',`ip`='" . $details['ip'] . "',`description`='" . $details['description'] . "', `slave_type`='" . $details['slave_type'] . "', `object_address`='" . $details['object_address'] . "', `points`='" . $details['points'] . "', `common_asdu`='" . $details['common_asdu'] . "',`short_pulse`='" . $details['short_pulse'] . "',`long_pulse`='" . $details['long_pulse'] . "',`select_before_execute`='" . $details['select_before_execute'] . "',`operate_p1`='" . $details['operate_p1'] . "',`operate_p2`='" . $details['operate_p2'] . "',`updateon`='" . $details['updateon'] . "' where mapid='" . $details['mapid'] . "' ";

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

    public function add($details)
    {
        $q1 = "Insert into map_for_command (`mapid`,`device`,`description`,`ip`,`slave_type`,`object_address`,`points`,`common_asdu`,`short_pulse`,`long_pulse`,`select_before_execute`,`operate_p1`,`operate_p2`,`updateon`) values ('" . $details['mapid'] . "','" . $details['device'] . "','" . $details['description'] . "','" . $details['ip'] . "','" . $details['slave_type'] . "','" . $details['object_address'] . "','" . $details['points'] . "','" . $details['common_asdu'] . "','" . $details['short_pulse'] . "','" . $details['long_pulse'] . "','" . $details['select_before_execute'] . "','" . $details['operate_p1'] . "','" . $details['operate_p2'] . "','" . $details['updateon'] . "')";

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
}
