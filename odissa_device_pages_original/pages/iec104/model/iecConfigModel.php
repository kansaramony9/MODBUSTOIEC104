<?php

require_once 'controller/db_connection.php';

class IECConfigModel
{
    public $db;

    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }

    public function getConfigurations()
    {

        $q1 = "select * from iecConfig order by srno desc limit 1";
        $re1 = $this->db->query($q1);
        $details = $re1->fetchArray(SQLITE3_ASSOC);
        if (!$details) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return $details;
        }
    }

    public function updateConfig($updatedConfigDetails)
    {
        $q1 = "Update iecConfig set `port` = '" . $updatedConfigDetails['port'] . "',`ip1`='" . $updatedConfigDetails['ip1'] . "' ,`ip2`='" . $updatedConfigDetails['ip2'] . "',`ip3`='" . $updatedConfigDetails['ip3'] . "',`ip4`='" . $updatedConfigDetails['ip4'] . "',`stime`='" . $updatedConfigDetails['stime'] . "',`outtime`='" . $updatedConfigDetails['outtime'] . "',`short_pulse`='" . $updatedConfigDetails['short_pulse'] . "',`long_pulse`='" . $updatedConfigDetails['long_pulse'] . "',`t0`='" . $updatedConfigDetails['t0'] . "',
        `t1`='" . $updatedConfigDetails['t1'] . "',`t2`='" . $updatedConfigDetails['t2'] . "',`t3`='" . $updatedConfigDetails['t3'] . "',`k`='" . $updatedConfigDetails['k'] . "',`w`='" . $updatedConfigDetails['w'] . "',`asdu`='" . $updatedConfigDetails['asdu'] . "',`p1`='" . $updatedConfigDetails['p1'] . "',`penable`='" . $updatedConfigDetails['penable'] . "',`ctime`='" . $updatedConfigDetails['ctime'] . "'";
        // $q1 = "Update iecConfig set `port` = '" . $updatedConfigDetails['port'] . "',`ip1`='" . $updatedConfigDetails['ip1'] . "' ,`ip2`='" . $updatedConfigDetails['ip2'] . "',`ip3`='" . $updatedConfigDetails['ip3'] . "',`ip4`='" . $updatedConfigDetails['ip4'] . "',`stime`='" . $updatedConfigDetails['stime'] . "',`outtime`='" . $updatedConfigDetails['outtime'] . "',`ctype`='" . $updatedConfigDetails['ctype'] . "',`t0`='" . $updatedConfigDetails['t0'] . "',
        // `t1`='" . $updatedConfigDetails['t1'] . "',`t2`='" . $updatedConfigDetails['t2'] . "',`t3`='" . $updatedConfigDetails['t3'] . "',`k`='" . $updatedConfigDetails['k'] . "',`w`='" . $updatedConfigDetails['w'] . "',`asdu`='" . $updatedConfigDetails['asdu'] . "',`p1`='" . $updatedConfigDetails['p1'] . "',`penable`='" . $updatedConfigDetails['penable'] . "',`ctime`='" . $updatedConfigDetails['ctime'] . "'";

        $details = $this->db->query($q1);
        if (!$details) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return "success";
        }
    }
}
