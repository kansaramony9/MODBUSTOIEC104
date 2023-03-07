<?php
require_once 'controller/db_connection.php';

class di_str
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }
    public function getAllModbusDevice()
    {
        $q4 = "select * from card order by rowid";
        $re4 = $this->db->query($q4);
        $deviceList = array();
        while ($r4 = $re4->fetchArray(SQLITE3_ASSOC)) {
            $deviceList[$r4['rowid']] = $r4;
        }
        return $deviceList;
    }


}
