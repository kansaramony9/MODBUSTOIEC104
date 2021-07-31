<?php
require_once 'controller/db_connection.php';

class Parameter_name
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }
    public function getAllParameters()
    {
        $q3 = "select * from parameter_name";
        $re3 = $this->db->query($q3);

        $list = array();
        while ($r3 = $re3->fetchArray(SQLITE3_ASSOC)) {
            $list[$r3["id"]] = $r3["type"];

        }
        return $list;

        // return array($aidi_add, $di_add);
    }
    public function updateMap($mapVal, $deviceName)
    {
        $up = "Update parameter_name set map='$mapVal' where channel='" . $deviceName . "'";
        $re1 = $this->db->exec($up);
        if (!$re1) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            // echo $this->db->changes(), "updated successfully\n";
            return "success";

        }
    }

    public function updateAIDIDetails($aidiDetails)
    {
        $q2 = "Update parameter_name set `type`='" . $aidiDetails['type'] . "',`description`='" . $aidiDetails['description'] . "' where rowid='" . $aidiDetails['rowid'] . "'";

        $re1 = $this->db->exec($q2);
        if (!$re1) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            // echo $this->db->changes(), "updated successfully\n";
            return "success";

        }
    }
    public function getAllAIDIList()
    {
        $aidiList = array();
        $qq1 = "select * from parameter_name";
        $re10 = $this->db->query($qq1);
        while ($r4 = $re10->fetchArray(SQLITE3_ASSOC)) {
            $aidiList[$r4['rowid']] = $r4;
        }
        return $aidiList;
    }
}
