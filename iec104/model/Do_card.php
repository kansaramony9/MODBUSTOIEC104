<?php
require_once 'controller/db_connection.php';

class Do_card
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }
    public function getDOList()
    {
        $doList= array();
        $query = "select * from do_card ";
        $result = $this->db->query($query);
        while ($do = $result->fetchArray(SQLITE3_ASSOC)) {
            $doList[$do['rowid']] = $do;

            // if (strcmp(explode("-", $r3['channel'])[0], "DI") == 0) {
            //     array_push($di_add, $r3['channel']);
            // }

        }
        return $doList;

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

    public function update($doDetails)
    {

        $q2 = "Update do_card set `gpio`='" . $doDetails['gpio'] . "',
        `do_address`='" . $doDetails['do_address'] . "',
        `description`='" . $doDetails['description'] . "',
        `status`=" . $doDetails['status'] . "
          where rowid='" . $doDetails['rowid'] . "'";

        $re1 = $this->db->exec($q2);
        if (!$re1) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            // echo $this->db->changes(), "updated successfully\n";
            return "success";

        }
    }
  
}
