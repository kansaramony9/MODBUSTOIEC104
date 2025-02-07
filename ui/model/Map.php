<?php
require_once 'controller/db_connection.php';

class Map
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
        $q7 = "select * from map";
        $re8 = $this->db->query($q7);
        while ($r5 = $re8->fetchArray(SQLITE3_ASSOC)) {
            $mappingList[$r5['mapid']] = $r5;
        }
        return $mappingList;
    }

    public function getAllMappingListByRowId($rowid)
    {
        $q7 = "select * from map WHERE device = '$rowid'";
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
        $del = "delete from map where device='" . $rowid . "' ";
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
        $dee111 = "delete from map where mapid='" . $mapid . "' ";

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
        $q1 = "Update map set `device`='" . $details['device'] . "',`description`='" . $details['description'] . "',`bit_masking`='" . $details['bit_masking'] . "',`double_as_single`='" . $details['double_as_single'] . "',`slave_type`='" . $details['slave_type'] . "',    `address_type`='" . $details['address_type'] . "',`object_address`='" . $details['object_address'] . "',`points`='" . $details['points'] . "',`common_asdu`='" . $details['common_asdu'] . "',`lower_limit`='" . $details['lower_limit'] . "',`upper_limit`='" . $details['upper_limit'] . "',`group_id`='" . $details['group_id'] . "',`periodic_level`='" . $details['periodic_level'] . "',`percentage`='" . $details['percentage'] . "',`updateon`='" . $details['updateon'] . "',`b_yintercept`='" . $details['b_yintercept'] . "',`slope`='" . $details['slope'] . "',`event_log`='" . $details['event_log'] . "' where mapid='" . $details['mapid'] . "' ";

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
        $q1 = "Insert into map (`mapid`,`device`,`description`,`bit_masking`,`double_as_single`,`slave_type`,`address_type`,`object_address`,`points`,`common_asdu`,`lower_limit`,`upper_limit`,
        `group_id`,`periodic_level`,`percentage`,`updateon`,`b_yintercept`,`slope`,`event_log`) values ('" . $details['mapid'] . "','" . $details['device'] . "','" . $details['description'] . "','" . $details['bit_masking'] . "','" . $details['double_as_single'] . "','" . $details['slave_type'] . "','" . $details['address_type'] . "','" . $details['object_address'] . "','" . $details['points'] . "','" . $details['common_asdu'] . "','" . $details['lower_limit'] . "','" . $details['upper_limit'] . "',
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
}
