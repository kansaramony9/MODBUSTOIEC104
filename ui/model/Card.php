<?php
require_once 'controller/db_connection.php';

class Card
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }
    public function getAIDIUnmappedList()
    {
        $aidi_add = array();
        $di_add = array();
        $q3 = "select * from card where channel NOT LIKE 'DO-%' and map='0' ";
        $re3 = $this->db->query($q3);
        while ($r3 = $re3->fetchArray(SQLITE3_ASSOC)) {
            array_push($aidi_add, $r3['channel']);
            // if (strcmp(explode("-", $r3['channel'])[0], "DI") == 0) {
            //     array_push($di_add, $r3['channel']);
            // }

        }
        return $aidi_add;

        // return array($aidi_add, $di_add);
    }
    public function getDOUnmappedList()
    {
        $do_add = array();
        $q3 = "select * from card where channel LIKE 'DO-%' and map='0' ";
        $re3 = $this->db->query($q3);
        while ($r3 = $re3->fetchArray(SQLITE3_ASSOC)) {
            array_push($do_add, $r3['channel']);
            // if (strcmp(explode("-", $r3['channel'])[0], "DI") == 0) {
            //     array_push($di_add, $r3['channel']);
            // }

        }
        return $do_add;

        // return array($aidi_add, $di_add);
    }

    public function getAIDIDeviceByChannel($channel)
    {
        echo "\n channel : $channel";
        $aidi_add = array();
        $di_add = array();
        $q3 = "SELECT * FROM card WHERE channel = '$channel'";
        $re3 = $this->db->query($q3);
        while ($r3 = $re3->fetchArray(SQLITE3_ASSOC)) {
            return $r3;
            // if (strcmp(explode("-", $r3['channel'])[0], "DI") == 0) {
            //     array_push($di_add, $r3['channel']);
            // }

        }
        return null;

        // return array($aidi_add, $di_add);
    }

    public function updateMap($mapVal, $deviceName)
    {
        $up = "Update card set map='$mapVal' where channel='" . $deviceName . "'";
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
        $q2 = "Update card set `type`='" . $aidiDetails['type'] . "',`description`='" . $aidiDetails['description'] . "',`lower_limit`='" . $aidiDetails['lower_limit'] . "',`upper_limit`='" . $aidiDetails['upper_limit'] . "' where rowid='" . $aidiDetails['rowid'] . "'";

        $re1 = $this->db->exec($q2);
        if (!$re1) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            // echo $this->db->changes(), "updated successfully\n";
            return "success";
        }
    }
    public function updateGPIO($aidiDetails)
    {
        $q2 = "Update card set `gpio_no`='" . $aidiDetails['gpio_no'] . "' where rowid='" . $aidiDetails['rowid'] . "'";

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
        $qq1 = "select * from card ";
        $re10 = $this->db->query($qq1);
        while ($r4 = $re10->fetchArray(SQLITE3_ASSOC)) {
            $aidiList[$r4['rowid']] = $r4;
        }
        return $aidiList;
    }

    public function getAllDOList()
    {
        $aidiList = array();
        $qq1 = "select * from card WHERE channel LIKE 'DO-%'";
        $re10 = $this->db->query($qq1);
        while ($r4 = $re10->fetchArray(SQLITE3_ASSOC)) {
            $aidiList[$r4['rowid']] = $r4;
        }
        return $aidiList;
    }
}
