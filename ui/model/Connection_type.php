<?php
require_once 'controller/db_connection.php';

class Connection_type
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }

    /**
     * Returns all types of connections 
     */
    public function getAll()
    {
        $q4 = "select * from connection_type order by connection_type";
        $re4 = $this->db->query($q4);
        $deviceList = array();
        while ($r4 = $re4->fetchArray(SQLITE3_ASSOC)) {
            $deviceList[$r4['connection_type']] = $r4['description'];
        }
        return $deviceList;
    }
}
